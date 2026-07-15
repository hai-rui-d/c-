#include "config.hpp"
#include <iostream>
#include <sstream>//stringstream:字符串切割
#include <cstring>//strcmp:命令行参数比较
//生成默认的配置：三个传感器+控制台输出+两个滤波器
Config Config::default_config(){
    Config cfg;
    //这三个变量中，每个都是一个vector，用于存储对应的配置
    //cfg结构体下面的结构体，同时是模板类，用于存储不同的类型
    cfg.sensors = {{"temp", 500},{"humi", 500}, {"light", 1000}};//默认传感器配置
    cfg.filters = {{"outlier", 3.0}, {"moving_avg", 5.0}};//默认滤波配置：异常值滤波和移动平均滤波
    cfg.outputs = {"console"};//默认输出配置：控制台输出
    return cfg;
}
void Config::print_help(const char *prog_name)
{
    std::cout << "用法: " << prog_name << " [选项]\n"
            << "  --sensors <列表>   传感器配置，格式: 类型:毫秒,类型:毫秒,...\n"
            << "                    例如: temp:500,humi:500,co:1000\n"
            << "  --filters <列表>   滤波器配置，格式: 类型:参数,...\n"
            << "                    例如: outlier:3.0,moving_avg:5.0\n"
            << "  --output <列表>    输出目标: console,file:<路径>\n"
            << "  --help            显示此帮助信息\n";
}
//从命令行解析配置，支持--sensors/ --filters/--output/--help选项
// argc:/argv 来自main() 入口参数
Config Config::parse(int argc, char* argv[])
{
    //没有参数，使用默认变量配置
    if(argc == 1) return default_config();//这个默认值，是上面的定义，初始化的

    //单独 --help 打印帮助并且退出程序
    for(int i = 1; i < argc; ++i)
    {
        if(strcmp(argv[i],"--help") == 0)
        {
            print_help(argv[0]);
            exit(0);
        }
    }
    Config cfg;
    bool has_sensors = false, has_filters = false, has_outputs = false;
    //--------------
    //下一步在这里写循环解析参数
    for(int i = 1; i < argc; ++i)
    {
        if(strcmp(argv[i], "--sensors") == 0 && i + 1 < argc)
        {
            has_sensors = true;
            std::string s = argv[++i];
            std::stringstream ss(s);
            std::string token;
            //按逗号切分："temp:500,humi:500,co:1000"
            while(std::getline(ss, token, ','))//循环切割字符串，每个token是一个传感器配置
            {
                auto colon = token.find(":");
                if (colon == std::string::npos) continue;//没有冒号，跳过
                cfg.sensors.push_back({
                    token.substr(0, colon),//类型
                    std::stoi(token.substr(colon + 1))//采样间隔
                });
            }
        }
        else if(strcmp(argv[i], "--filters") == 0 && i + 1 < argc)
        {
            has_filters = true;
            std::string s = argv[++i];
            std::stringstream ss(s);
            std::string token;
            //按逗号切分："outlier:3.0,moving_avg:5.0"
            while(std::getline(ss, token, ','))//循环切割字符串，每个token是一个滤波器配置
            {
                auto colon = token.find(":");
                if (colon == std::string::npos) continue;//没有冒号，跳过
                cfg.filters.push_back({
                    token.substr(0, colon),//类型
                    std::stod(token.substr(colon + 1))//参数
                });
            }
        }
        else if (strcmp(argv[i], "--output") == 0 && i + 1 < argc) {
            has_outputs = true;
            std::string s = argv[++i];
            std::stringstream ss(s);
            std::string token;
            // 按逗号切分: "console,file:/tmp/data.csv"
            while (std::getline(ss, token, ','))
                cfg.outputs.push_back(token);
        }

    }


    //循环遍历命令行参数，解析传感器、滤波器和输出配置
    if(!has_sensors) cfg.sensors = Config::default_config().sensors;
    if(!has_filters) cfg.filters = Config::default_config().filters;
    if(!has_outputs) cfg.outputs = Config::default_config().outputs;

    return cfg;
}