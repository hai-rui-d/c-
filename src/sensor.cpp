#include "sensor.hpp"
#include <cstdlib> //std::rand()
#include <cmath> //std::sin()
#include <chrono> //std::this_thread::sleep_for()


//构造函数：初始化所有成员变量
Sensor::Sensor(const std::string& name,
                SensorType data_type,
            std::shared_ptr<ThreadSafeQueue<SensorData>> queue,
        int interval_ms)
        : name_(name)
        , data_type_(data_type)
        , queue_(std::move(queue))
        ,interval_ms_(interval_ms)
{}

//析构：先停止线程，再等待线程退出
Sensor::~Sensor(){
    stop();join();
}

void Sensor::start()
{
    if(running_.load())return;  //已经运行中，不再重复启动
    running_.store(true);
    thread_ = std::thread(&Sensor::run_loop, this);//绑定成员函数
}
//请求停止（只设标志位，不阻塞）
void Sensor::stop(){
    running_.store(false);
}

void Sensor::join()
{
    if(thread_.joinable())
        thread_.join();
}
//采集线程主循环：周期性生成数据并推入队列
void Sensor::run_loop()
{
    while(running_.load()){
        double value = generate_value();//子类实现具体采样逻辑
        SensorData data;
        data.type = data_type_;
        data.sensor_id = seq_;
        data.value = static_cast<float>(value);
        data.timestamp = std::chrono::system_clock::now();//当前时间

        queue_->push(std::move(data)); //推入线程安全队列
        seq_++;

        //分段睡眠实现"可打断的等待队列"
        for(int waited = 0; waited < interval_ms_&& running_.load(); waited+= 50){
        std::this_thread::sleep_for(std::chrono::milliseconds(50));        
        } 
    }       
}
// ============== 具体传感器实现 ==============

// 温度传感器：模拟 20~35°C 范围，偶尔产生跳变模拟异常
double TemperatureSensor::generate_value() {
    static double base = 27.5;                          // 基准温度
    base += (std::rand() % 100 - 50) * 0.01;            // 小幅随机波动
    if (base < 20.0) base = 20.0;
    if (base > 35.0) base = 35.0;
    if (std::rand() % 100 < 5)                           // 5% 概率产生异常跳变
        return base + (std::rand() % 100) * 0.05 + 4.0;
    return base + (std::rand() % 100) * 0.05;
}

// 湿度传感器：模拟 30~80% 范围
double HumiditySensor::generate_value() {
    static double base = 55.0;
    base += (std::rand() % 100 - 50) * 0.02;
    if (base < 30.0) base = 30.0;
    if (base > 80.0) base = 80.0;
    return base + (std::rand() % 100) * 0.1;
}
// 气压传感器：模拟 950~1050 hPa 范围
double PressureSensor::generate_value() {
    static double base = 1013.0;                        // 标准大气压
    base += (std::rand() % 100 - 50) * 0.1;              // 缓慢漂移
    if (base < 950.0) base = 950.0;
    if (base > 1050.0) base = 1050.0;
    return base + (std::rand() % 100) * 0.05;
}

// 光照传感器：模拟 0~1000 lux 范围
double LightSensor::generate_value() {
    static double base = 300.0;
    base += (std::rand() % 100 - 50) * 2.0;              // 光照变化快
    if (base < 0.0) base = 0.0;
    if (base > 1000.0) base = 1000.0;
    return base + (std::rand() % 100) * 1.0;
}
//工厂函数：根据类型字符串创建对应的传感器对象
//type:"temperature"|"humidity"|"pressure"|"light"
std::unique_ptr<Sensor> create_sensor(
    const std::string &type,
    std::shared_ptr<ThreadSafeQueue<SensorData>> queue,
    int interval_ms
)
{
    if (type == "temp")
    return std::make_unique<TemperatureSensor>(
        "temperature", SensorType::Temperature, std::move(queue),interval_ms);
    if (type == "humi")
    return std::make_unique<HumiditySensor>(
        "humidity", SensorType::Humidity, std::move(queue),interval_ms);
    if (type == "press")
    return std::make_unique<PressureSensor>(
        "pressure", SensorType::Pressure, std::move(queue),interval_ms);
    if (type == "light")
    return std::make_unique<LightSensor>(
        "light", SensorType::Light, std::move(queue),interval_ms);
    return nullptr;
}