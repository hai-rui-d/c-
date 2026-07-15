#ifndef SENSOR_PIPELINE_FILTER_HPP
#define SENSOR_PIPELINE_FILTER_HPP

#include <memory>
#include <vector>
#include "sensor.hpp"

class Filter{
public:
    virtual ~Filter() = default;
    virtual SensorData process(const SensorData &data) = 0;
    [[nodiscard]] virtual std::string name() const = 0;
};

class MovingAverageFilter : public Filter{
public:
    explicit MovingAverageFilter(int window_size);
    SensorData process(const SensorData &data) override;
    std::string name() const override {return "MAvg";}
private:
    struct ChannelHistory{
        std::vector<double> values;
        double sum = 0.0;
        int idx = 0;
        int count = 0;
    };
    int window_size_;
    ChannelHistory temp_, humi_, press_, light_;
    ChannelHistory &get_history(SensorType t);
};

class OutlierFilter : public Filter{
public:
    explicit OutlierFilter(double threshold);
    SensorData process(const SensorData &data) override;
    std::string name() const override {return "Outlier";}
private:
    struct ChannelStats{
        double mean = 0.0;
        double sq_sum = 0.0;
        int count = 0;
    };
    double threshold_;
    ChannelStats temp_, humi_, press_, light_;
    ChannelStats &get_stats(SensorType t);
};

[[nodiscard]] std::unique_ptr<Filter> create_filter(const std::string &type, double param);
#endif //SENSOR_PIPELINE_FILTER_HPP
