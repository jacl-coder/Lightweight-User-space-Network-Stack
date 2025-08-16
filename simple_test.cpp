#include <iostream>
#include <string>
#include <memory>
#include "src/utils/logger.hpp"
#include "src/utils/config_parser.hpp"
#include "src/interface/mock_interface.hpp"

using namespace lwip;

int main() {
    std::cout << "=== Simple Network Stack Test ===" << std::endl;
    
    // 测试日志系统
    Logger::instance().set_level(LogLevel::DEBUG);
    LOG_INFO("Logger test - INFO message");
    LOG_DEBUG("Logger test - DEBUG message");
    LOG_WARN("Logger test - WARN message");
    LOG_ERROR("Logger test - ERROR message");
    
    // 测试配置解析
    StackConfig config;
    ConfigParser parser;
    if (parser.parse_file("stack_config.conf", config)) {
        std::cout << "Configuration loaded successfully:" << std::endl;
        std::cout << "  Interface: " << config.interface_name << std::endl;
        std::cout << "  IP Address: " << config.ip_address << std::endl;
        std::cout << "  Netmask: " << config.netmask << std::endl;
        std::cout << "  MTU: " << config.mtu << std::endl;
    } else {
        std::cout << "Failed to load configuration" << std::endl;
        return 1;
    }
    
    // 测试MockInterface
    std::cout << "\nTesting MockInterface..." << std::endl;
    auto mock_interface = std::make_unique<MockInterface>();
    
    if (mock_interface->init()) {
        std::cout << "MockInterface initialized successfully" << std::endl;
        
        if (mock_interface->start()) {
            std::cout << "MockInterface started successfully" << std::endl;
            
            // 测试发送数据
            std::vector<uint8_t> test_data = {0x01, 0x02, 0x03, 0x04};
            if (mock_interface->send_frame(test_data)) {
                std::cout << "Data sent successfully" << std::endl;
            }
            
            // 等待一段时间让模拟线程生成数据
            std::cout << "Waiting for simulated network activity..." << std::endl;
            std::this_thread::sleep_for(std::chrono::seconds(3));
            
            // 测试接收数据
            std::vector<uint8_t> received_data;
            if (mock_interface->receive_frame(received_data)) {
                std::cout << "Received data of size: " << received_data.size() << std::endl;
            } else {
                std::cout << "No data received yet" << std::endl;
            }
            
            mock_interface->shutdown();
            std::cout << "MockInterface shutdown" << std::endl;
        } else {
            std::cout << "Failed to start MockInterface" << std::endl;
        }
    } else {
        std::cout << "Failed to initialize MockInterface" << std::endl;
    }
    
    std::cout << "\n=== Test completed successfully ===" << std::endl;
    return 0;
}