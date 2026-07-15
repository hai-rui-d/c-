#include "pipeline.hpp"
#include <iostream>
#include <csignal>

namespace {
    Pipeline* g_pipeline_{nullptr};
    void handler(int){
        if(g_pipeline_)
        {
            std::cout<< "\n捕获到 SIGINT 信号，正在关闭...\n";
            g_pipeline_->shutdown();
        }
    }
}

Pipeline::Pipeline(const Config& cfg)
: config_(cfg)
, raw_queue_(std::make_shared<ThreadSafeQueue<SensorData>>())
, filtered_queue_(std::make_shared<ThreadSafeQueue<FilteredItem>>())
{}

Pipeline::~Pipeline()
{
    shutdown();
}

void Pipeline::run()
{
    std::cout<< "=== Sensor Pipeline 启动===\n传感器：";
    for(auto& sc : config_.sensors)
    {
        std::cout<< sc.type << "("<< sc.interval_ms << "ms) ";
    }
    std::cout<< " \n滤波器: ";
    for(auto& fc : config_.filters)
    std::cout<<fc.type<< " ";
    std::cout<< std::endl;

    //1. 创建所有组件
    for (auto & sc : config_.sensors)
    {
        auto s = create_sensor(sc.type, raw_queue_, sc.interval_ms);
        if(s) sensors_.push_back(std::move(s));
        else std::cerr << "[警告] 未知传感器类型: " << sc.type << std::endl;
    }
    for (auto& fc : config_.filters)
    {
        auto f = create_filter(fc.type, fc.param);
        if (f) filters_.push_back(std::move(f));
        else std::cerr << "[警告] 未知滤波器类型: " << fc.type << std::endl;
    }
    for (auto& out : config_.outputs)
    {
        auto o = create_output(out);
        if (o) outputs_.push_back(std::move(o));
        else std::cerr << "[警告] 未知输出类型: " << out << std::endl;
    }

    if (sensors_.empty()) {
        std::cerr << "[错误] 没有可用的传感器，程序退出" << std::endl;
        return;
    }

    //2. 注册信号处理器
    g_pipeline_ = this;
    std::signal(SIGINT, handler);

    //3. 启动所有传感器线程
    for(auto& s : sensors_) s->start();

    //4. 启动滤波线程和输出线程
    running_.store(true);
    filter_thread_ = std::thread(&Pipeline::filter_loop, this);
    output_thread_ = std::thread(&Pipeline::output_loop, this);

    //5. 主线程等待
    while(running_.load())
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }

    //6. 等待所有线程退出
    if(filter_thread_.joinable()) filter_thread_.join();
    if(output_thread_.joinable()) output_thread_.join();
    for(auto & s : sensors_) s->join();
    for(auto & o : outputs_) o->flush();

    std::cout<< "=== Sensor Pipeline 停止===" << std::endl;
    g_pipeline_ = nullptr;
}

void Pipeline::shutdown()
{
    if(!running_.exchange(false)) return;
    for(auto& s : sensors_) s->stop();
}

void Pipeline::filter_loop()
{
    while(running_.load())
    {
        try {
            auto data = raw_queue_->wait_and_pop(running_, 100);
            if (!data) continue;
            SensorData cur = *data;
            std::string status = "OK";

            for(size_t i = 0; i < filters_.size(); i++)
            {
                SensorData before = cur;
                cur = filters_[i]->process(cur);
                if(std::abs(cur.value - before.value) > 0.001 && filters_[i]->name() == "Outlier")
                    status = "OUTLIER";
            }
            filtered_queue_->push({*data, cur, status});
        } catch (const std::exception& e) {
            std::cerr << "[异常] filter_loop: " << e.what() << std::endl;
        }
    }
}

void Pipeline::output_loop()
{
    while(running_.load())
    {
        try {
            auto item = filtered_queue_->wait_and_pop(running_, 100);
            if (!item) continue;

            auto & [raw, filtered, status] = *item;
            for(auto & o : outputs_)
            {
                o->write(raw, filtered, status);
            }
        } catch (const std::exception& e) {
            std::cerr << "[异常] output_loop: " << e.what() << std::endl;
        }
    }
}
