#ifndef SENSOR_PIPELINE_PIPELINE_HPP
#define SENSOR_PIPELINE_PIPELINE_HPP

#include <memory>
#include <vector>
#include <thread>
#include <atomic>

#include "config.hpp"
#include "sensor.hpp"
#include "filter.hpp"
#include "output.hpp"
#include "thread_safe_queue.hpp"

// 管道编排：管理整个数据流的生命周期
class Pipeline {
public:
    explicit Pipeline(const Config& cfg);
    ~Pipeline();

    void run();       // 启动所有组件
    void shutdown();  // 停止所有组件

private:
    void filter_loop();   // 滤波线程主循环
    void output_loop();   // 输出线程主循环

    Config config_;
    std::vector<std::unique_ptr<Sensor>> sensors_;
    std::vector<std::unique_ptr<Filter>> filters_;
    std::vector<std::unique_ptr<Output>> outputs_;

    // 一级队列：传感器 -> 滤波器
    std::shared_ptr<ThreadSafeQueue<SensorData>> raw_queue_;

    // 二级队列：滤波器 -> 输出（附带滤波状态）
    struct FilteredItem {
        SensorData raw;
        SensorData filtered;
        std::string status;
    };
    std::shared_ptr<ThreadSafeQueue<FilteredItem>> filtered_queue_;

    std::thread filter_thread_;
    std::thread output_thread_;
    std::atomic<bool> running_{false};
};

#endif //SENSOR_PIPELINE_PIPELINE_HPP
