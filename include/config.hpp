#ifndef SENSOR_PIPELINE_CONFIG_HPP
#define SENSOR_PIPELINE_CONFIG_HPP

#include <string>
#include <vector>

struct Config{
    //传感器配置：类型+采样间隔（毫秒）
    struct SensorCfg{
        std::string type;
        int interval_ms;
    };
    //滤波配置:类型+参数
    struct FilterCfg{
        std::string type;
        double param;
    };
    std::vector<SensorCfg> sensors;
    std::vector<FilterCfg> filters;
    std::vector<std::string> outputs;

    [[nodiscard]] static Config parse(int argc, char* argv[]);
    [[nodiscard]] static Config default_config();
    static void print_help(const char *prog_name);

};

#endif //SENSOR_PIPELINE_CONFIG_HPP
