#include "pipeline.hpp"
#include "config.hpp"
#include <iostream>

//入口函数：解析命令行参数->创建管道->启动运行
int main(int argc, char * argv[])
{
    Config cfg = Config::parse(argc, argv);//解析命令行配置
    Pipeline pipeline(cfg);//创建管道
    pipeline.run();//启动（ctrl+c 退出）
    
    return 0;
}