#include "output.hpp"
#include <iostream>
#include <iomanip> //std::put_time, std::setprecision


//控制台输出：格式化为：[HH:MM:SS] temp 25.5->27.8

// system_clock::to_time_t() — 把 C++ 的 time_point 转成 C 的 time_t
// std::put_time — <iomanip> 提供的格式化时间输出
// 输出格式：时间 | 类型 #ID | 原始值 → 滤波值

void ConsoleOutput::write(const SensorData& raw, const SensorData& filtered, const std::string& status) {
    //把time_point转化可打印的时间字符串
    auto tt = std::chrono::system_clock::to_time_t(raw.timestamp);
    auto tm = *std::localtime(&tt);
    std::string type_str = SensorData::type_to_string(raw.type);
    
    std::cout << "[" << std::put_time(&tm, "%H:%M:%S") 
    << "] " << type_str << " #" << raw.sensor_id 
    << " | " << std::fixed << std::setprecision(1)
    <<raw.value<<"->"<<filtered.value;
    if(status == "OUTLIER")
    std::cout << " (OUTLIER)";
    std::cout << std::endl;
}
// 文件输出：打开文件并写入 CSV 表头
FileOutput::FileOutput(const std::string& path) {
    file_.open(path);
    if (file_.is_open())
        file_ << "timestamp,type,sensor_id,raw,filtered,status\n";  // CSV 表头
}

// 析构：自动关闭文件（ofstream 析构会调用 close()）
FileOutput::~FileOutput() {
    if (file_.is_open()) file_.close();
}

// 以 CSV 格式追加一行数据
void FileOutput::write(const SensorData& raw, const SensorData& filtered, const std::string& status) {
    if (!file_.is_open()) return;
    auto tt = std::chrono::system_clock::to_time_t(raw.timestamp);
    auto tm = *std::localtime(&tt);

    file_ << std::put_time(&tm, "%Y-%m-%d %H:%M:%S") << ","
          << SensorData::type_to_string(raw.type) << ","
          << raw.sensor_id << ","
          << raw.value << "," << filtered.value << ","
          << status << "\n";
}

// 强制刷入磁盘
void FileOutput::flush() {
    if (file_.is_open()) file_.flush();
}
// 工厂函数：根据规范字符串创建对应的输出对象
// "console" → ConsoleOutput, "file:/path" → FileOutput
std::unique_ptr<Output> create_output(const std::string& spec) {
    if (spec == "console")
        return std::make_unique<ConsoleOutput>();
    std::string prefix = "file:";
    if (spec.substr(0, prefix.size()) == prefix)
        return std::make_unique<FileOutput>(spec.substr(prefix.size()));
    return nullptr;
}