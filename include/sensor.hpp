#ifndef SENSOR_PIPELINE_SENSOR_HPP
#define SENSOR_PIPELINE_SENSOR_HPP

#include <memory>
#include <string>
#include <thread>
#include <atomic>

#include "sensor_data.hpp"
#include "thread_safe_queue.hpp"

class Sensor{
public:
    Sensor(const std::string& name, SensorType data_type,
    std::shared_ptr<ThreadSafeQueue<SensorData>> queue, int interval_ms);
    virtual ~Sensor();

    void start();
    void stop();
    void join();
    [[nodiscard]] bool is_running() const{ return running_.load();}
    [[nodiscard]] const std::string& name() const{return name_;}

protected:
    virtual double generate_value() = 0;

private:
    void run_loop();

    std::string name_;
    SensorType data_type_;
    std::shared_ptr<ThreadSafeQueue<SensorData>> queue_;
    std::atomic<bool> running_{false};
    std::thread thread_;
    int interval_ms_;
    uint32_t seq_{0};
};

class TemperatureSensor : public Sensor{
public:
    using Sensor::Sensor;
protected:
    double generate_value() override;
};

class HumiditySensor : public Sensor{
public:
    using Sensor::Sensor;
protected:
    double generate_value() override;
};

class PressureSensor : public Sensor{
public:
    using Sensor::Sensor;
protected:
    double generate_value() override;
};

class LightSensor : public Sensor{
public:
    using Sensor::Sensor;
protected:
    double generate_value() override;
};

[[nodiscard]] std::unique_ptr<Sensor> create_sensor(
    const std::string &type,
    std::shared_ptr<ThreadSafeQueue<SensorData>> queue,
    int interval_ms
);

#endif //SENSOR_PIPELINE_SENSOR_HPP
