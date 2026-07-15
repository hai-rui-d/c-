#include "filter.hpp"
#include <cmath>
#include <iostream>


//=========滑动平均滤波器================

//构造函数：初始化窗口大小，为每种数据类型分配缓冲区
MovingAverageFilter::MovingAverageFilter(int window_size)
    : window_size_(window_size)
{
    temp_.values.resize(window_size, 0.0);
    humi_.values.resize(window_size, 0.0);
    press_.values.resize(window_size, 0.0);
    light_.values.resize(window_size, 0.0);
}
//根据传感器类型返回对应的历史记录引用
MovingAverageFilter::ChannelHistory &MovingAverageFilter::get_history(SensorType t)
{
    switch(t){
        case SensorType::Temperature:
            return temp_;
        case SensorType::Humidity:
            return humi_;
        case SensorType::Pressure:
            return press_;
        case SensorType::Light:
            return light_;
    }
    return temp_;//fallback(不会执行到这里)
}

/// @brief 处理传感器数据，返回滤波后的数据
/// @param data 传感器数据
/// @return 滤波后的传感器数据
//环形缓冲区的写法，每次处理一个数据点，更新缓冲区
SensorData MovingAverageFilter::process(const SensorData &data)
{
    auto &h = get_history(data.type);
    //缓冲区已满—》先减掉即将被覆盖的就值
    if(h.count >= window_size_)
    {h.sum -= h.values[h.idx];}
    h.values[h.idx] = data.value; //写入当前位置
    h.sum += data.value; //累加新值
    h.idx = (h.idx + 1) % window_size_; //指针前移
    if(h.count < window_size_) h.count++;

    SensorData result = data;//复制原始数据点
    result.value = h.sum / h.count;//平均值替换原始值
    return result;
    
}

//===========异常值滤波器================
//构造函数：设置异常判定的阈值倍数、
OutlierFilter::OutlierFilter(double threshold)
    : threshold_(threshold)
{
}
//根据传感器类型返回类型对应的统计信息引用
OutlierFilter::ChannelStats &OutlierFilter::get_stats(SensorType t)
{
    switch(t)
    {
        case SensorType::Temperature:
            return temp_;
        case SensorType::Humidity:
            return humi_;
        case SensorType::Pressure:
            return press_;
        case SensorType::Light:
            return light_;
    }
    return temp_;//fallback(不会执行到这里)
}
SensorData OutlierFilter::process(const SensorData &data)
{
    auto &s = get_stats(data.type);

    //冷启动阶段（前五个数据点）：不判定异常，只更新统计
    if(s.count < 5)
    {
        s.count++;
        double delta = data.value - s.mean;
        s.mean += delta / s.count;
        s.sq_sum += delta * (data.value - s.mean);
        return data;
    }
     // 计算标准差
    double variance = (s.count > 1) ? s.sq_sum / (s.count - 1) : 1.0;
    double stddev = std::sqrt(variance);

    // 判定：|当前值 - 均值| > 阈值倍标准差 → 异常
    if (std::abs(data.value - s.mean) > threshold_ * stddev) {
        SensorData result = data;
        result.value = s.mean;   // 用均值替代异常值
        return result;
    }

    // 正常值：更新统计信息
    s.count++;
    double delta = data.value - s.mean;
    s.mean += delta / s.count;
    s.sq_sum += delta * (data.value - s.mean);
    return data;
}    
//工厂函数：根据类型字符串和参数创建对应的滤波器对象、
std::unique_ptr<Filter> create_filter(const std::string &type,double param)
{
    if (type == "moving_avg")
    return std::make_unique<MovingAverageFilter>(static_cast<int>(param));
    if (type == "outlier")
    return std::make_unique<OutlierFilter>(param);
    return nullptr;
}

