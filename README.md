# Sensor Pipeline — C++17 练手项目

模拟多类型传感器数据采集、实时滤波处理、多路输出的异步流水线。
全程从零手写，用于练习 C++ 核心特性：面向对象设计、多线程编程、泛型编程、现代 C++ 语法。

> 纯 C++17 实现，零第三方依赖，适合学习与实验。

## 项目结构

```
sensor_pipeline/
├── include/            # 头文件
│   ├── config.hpp          — 命令行参数解析
│   ├── sensor_data.hpp     — 传感器数据类型定义
│   ├── thread_safe_queue.hpp — 线程安全队列（模板）
│   ├── sensor.hpp          — 传感器抽象基类 + 派生类
│   ├── filter.hpp          — 滤波器抽象基类 + 实现
│   ├── output.hpp          — 输出抽象基类 + 实现
│   └── pipeline.hpp        — 管道编排
├── src/                # 源文件
│   ├── main.cpp
│   ├── config.cpp
│   ├── sensor.cpp
│   ├── filter.cpp
│   ├── output.cpp
│   └── pipeline.cpp
├── CMakeLists.txt
├── Makefile
├── README.md
└── .gitignore
```

## 编译与运行

```bash
# 方式一：make（推荐）
make
./sensor_pipeline

# 方式二：直接 g++
g++ -std=c++17 -Wall -Wextra -Wpedantic -I include \
    -o sensor_pipeline \
    src/main.cpp src/config.cpp src/sensor.cpp \
    src/filter.cpp src/output.cpp src/pipeline.cpp
./sensor_pipeline
```

## 功能特性

| 模块 | 功能 |
|------|------|
| **传感器** | Temperature / Humidity / Pressure / Light 四种模拟传感器 |
| **滤波器** | 滑动平均滤波（环形缓冲区 O(1) 实现）、异常值滤波（Welford 递推统计） |
| **输出** | 控制台格式化打印、CSV 文件写入 |
| **管线** | 两级线程安全队列，传感器→滤波→输出全异步流水线 |
| **退出** | `Ctrl+C` 优雅关闭，等待线程安全退出 |

## 命令行参数

| 参数 | 说明 |
|------|------|
| `--sensors` | 传感器配置，格式 `类型:间隔ms,...` |
| `--filters` | 滤波器配置，格式 `类型:参数,...` |
| `--output` | 输出目标：`console` 或 `file:路径` |
| `--help` | 帮助信息 |

示例：

```bash
# 自定义配置
./sensor_pipeline --sensors temp:200,humi:500,press:1000 \
                  --filters moving_avg:5,outlier:3.0 \
                  --output console,file:data.csv

# 默认配置（3传感器 + 2滤波器 + 控制台输出）
./sensor_pipeline
```

## 依赖

- GCC 7+（支持 C++17）
- 无需第三方库

## 学习要点

- 抽象基类与纯虚函数、`using` 继承构造函数
- 工厂模式创建对象
- `std::thread` 多线程、`std::atomic` 原子操作
- `std::mutex` / `std::condition_variable` 线程同步
- 环形缓冲区实现滑动窗口 O(1)
- Welford 递推算法计算均值和方差
- `std::chrono` 时间处理
- `[[nodiscard]]` 现代 C++ 特性
