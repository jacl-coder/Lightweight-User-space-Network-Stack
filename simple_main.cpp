#include <iostream>
#include <memory>
#include <thread>
#include <chrono>
#include <atomic>
#include <fcntl.h>
#include <unistd.h>
#include "src/utils/logger.hpp"
#include "src/utils/config_parser.hpp"
#include "src/interface/mock_interface.hpp"

using namespace lwip;

class SimpleStack {
public:
    SimpleStack() : running_(false) {}
    
    bool initialize(std::unique_ptr<NetworkInterface> interface) {
        if (!interface) {
            LOG_ERROR("Invalid network interface");
            return false;
        }
        
        interface_ = std::move(interface);
        if (!interface_->init()) {
            LOG_ERROR("Failed to initialize network interface");
            return false;
        }
        
        LOG_INFO("Simple stack initialized successfully");
        return true;
    }
    
    void start() {
        if (!interface_) {
            LOG_ERROR("No interface available");
            return;
        }
        
        if (!interface_->start()) {
            LOG_ERROR("Failed to start interface");
            return;
        }
        
        running_ = true;
        
        // 启动接收线程
        receive_thread_ = std::thread([this]() {
            while (running_) {
                std::vector<uint8_t> buffer;
                if (interface_->receive_frame(buffer)) {
                    LOG_INFO("Received packet of size: " + std::to_string(buffer.size()));
                }
                std::this_thread::sleep_for(std::chrono::milliseconds(100));
            }
        });
        
        LOG_INFO("Simple stack started");
    }
    
    void stop() {
        running_ = false;
        if (receive_thread_.joinable()) {
            receive_thread_.join();
        }
        if (interface_) {
            interface_->shutdown();
        }
        LOG_INFO("Simple stack stopped");
    }
    
private:
    std::unique_ptr<NetworkInterface> interface_;
    std::thread receive_thread_;
    std::atomic<bool> running_;
};

int main() {
    std::cout << "=== Simple Network Stack ===" << std::endl;
    
    // 设置日志级别
    Logger::instance().set_level(LogLevel::INFO);
    LOG_INFO("Starting simple network stack...");

    // 检查TUN设备是否可用
    std::cout << "Checking TUN device availability..." << std::endl;
    int tun_fd = open("/dev/net/tun", O_RDWR);
    bool tun_available = (tun_fd >= 0);
    if (tun_fd >= 0) {
        std::cout << "TUN device is available" << std::endl;
        close(tun_fd);
    } else {
        std::cout << "WARNING: Cannot open /dev/net/tun" << std::endl;
        std::cout << "Using MockInterface for simulation" << std::endl;
    }

    // 加载配置
    StackConfig config;
    ConfigParser parser;
    if (!parser.parse_file("stack_config.conf", config)) {
        LOG_ERROR("Failed to load configuration");
        std::cout << "ERROR: Failed to load configuration file 'stack_config.conf'" << std::endl;
        return 1;
    }
    std::cout << "Configuration loaded successfully" << std::endl;

    // 初始化简单网络栈
    SimpleStack stack;
    std::unique_ptr<NetworkInterface> interface;
    
    if (tun_available) {
        std::cout << "Using TUN interface..." << std::endl;
        // 这里可以添加TUN接口创建
        interface = std::make_unique<MockInterface>(); // 暂时还是用Mock
    } else {
        std::cout << "Using Mock interface..." << std::endl;
        interface = std::make_unique<MockInterface>();
    }
    
    if (!stack.initialize(std::move(interface))) {
        LOG_ERROR("Failed to initialize network stack");
        std::cout << "ERROR: Failed to initialize network stack" << std::endl;
        return 1;
    }
    std::cout << "Network stack initialized successfully" << std::endl;

    // 启动网络栈
    stack.start();
    std::cout << "Network stack started successfully" << std::endl;

    // 等待用户输入退出
    std::cout << std::endl;
    std::cout << "Network stack is running." << std::endl;
    std::cout << "Press Enter to exit." << std::endl;
    std::cin.get();

    stack.stop();
    std::cout << "Network stack stopped." << std::endl;
    return 0;
}