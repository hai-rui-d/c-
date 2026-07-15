#ifndef SENSOR_PIPELINE_SENSOR_DATA_HPP
#define SENSOR_PIPELINE_SENSOR_DATA_HPP

#include <cstdint>
#include <string>
#include <chrono>

//枚举传感器类型
enum class SensorType{
    Temperature,
    Humidity,
    Pressure,
    Light
};
struct SensorData{
    SensorType type;
    uint32_t sensor_id;
    float value;
    std::chrono::system_clock::time_point timestamp;

    //将传感器类型枚举为可读字符串
    [[nodiscard]] static std::string type_to_string(SensorType t)
    {
        switch(t)
        {
            case SensorType::Temperature:
            return "TEMP";
            case SensorType::Humidity:
            return "HUMI";   
            case SensorType::Pressure:
            return "PRES";
            case SensorType::Light:
            return "LIGHT";
        }
            return "UNKNOWN";

    }
};
#endif //SENSOR_PIPELINE_S