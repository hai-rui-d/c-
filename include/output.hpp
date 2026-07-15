#ifndef SENSOR_PIPELINE_OUTPUT_HPP
#define SENSOR_PIPELINE_OUTPUT_HPP

#include <memory>
#include <string>
#include <fstream>
#include "sensor_data.hpp"

class Output
{
public:
    virtual ~Output() = default;
    virtual void write(const SensorData& raw, const SensorData& filtered, const std::string& status) = 0;
    virtual void flush() {}
};

class ConsoleOutput : public Output
{
public:
    void write(const SensorData& raw, const SensorData& filtered, const std::string& status) override;
};

class FileOutput : public Output
{
public:
    explicit FileOutput(const std::string& filename);
    ~FileOutput() override;
    void write(const SensorData& raw, const SensorData& filtered, const std::string& status) override;
    void flush() override;
private:
    std::ofstream file_;
};

[[nodiscard]] std::unique_ptr<Output> create_output(const std::string& spec);

#endif //SENSOR_PIPELINE_OUTPUT_HPP
