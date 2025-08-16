#include <iostream>
#include <memory>
#include <thread>
#include <chrono>
#include "src/utils/logger.hpp"
#include "src/interface/mock_interface.hpp"

using namespace lwip;

int main() {
    std::cout << "=== Minimal Network Stack Test ===" << std::endl;
    
    // 设置日志
    Logger::instance().set_level(LogLevel::INFO);
    LOG_INFO("Starting minimal test");
    
    // 创建MockInterface
    auto interface = std::make_unique<MockInterface>();
    
    if (!interface->init()) {
        std::cout << "Failed to initialize interface" << std::endl;
        return 1;
    }
    
    if (!interface->start()) {
        std::cout << "Failed to start interface" << std::endl;
        return 1;
    }
    
    std::cout << "Interface started successfully" << std::endl;
    
    // 运行一段时间
    for (int i = 0; i < 5; i++) {
        std::cout << "Running... " << (i + 1) << "/5" << std::endl;
        
        // 发送测试数据
        std::vector<uint8_t> test_data = {0x01, 0x02, 0x03, 0x04};
        interface->send_frame(test_data);
        
        // 尝试接收数据
        std::vector<uint8_t> received_data;
        if (interface->receive_frame(received_data)) {
            std::cout << "Received data: " << received_data.size() << " bytes" << std::endl;
        }
        
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
    
    // 停止接口
    interface->shutdown();
    std::cout << "Interface shutdown" << std::endl;
    
    std::cout << "=== Test completed ===" << std::endl;
    return 0;
}