#include "core/stack_manager.hpp"
#include "interface/network_interface.hpp"
#include "interface/mock_interface.hpp"
#include "utils/logger.hpp"
#include "utils/config_parser.hpp"
#include <iostream>
#include <cstring>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>

int main([[maybe_unused]] int argc, [[maybe_unused]] char* argv[]) {
    using namespace lwip;
    
    std::cout << "=== Lightweight User-space Network Stack ===" << std::endl;
    
    // 设置日志级别
    Logger::instance().set_level(LogLevel::DEBUG);
    LOG_INFO("Starting network stack...");

    // 检查TUN设备是否可用
    std::cout << "Checking TUN device availability..." << std::endl;
    int tun_fd = open("/dev/net/tun", O_RDWR);
    bool tun_available = (tun_fd >= 0);
    if (tun_fd >= 0) {
        std::cout << "TUN device is available" << std::endl;
        close(tun_fd);
    } else {
        std::cout << "WARNING: Cannot open /dev/net/tun: " << strerror(errno) << std::endl;
        std::cout << "This may be due to:" << std::endl;
        std::cout << "1. Running without root privileges" << std::endl;
        std::cout << "2. TUN module not loaded" << std::endl;
        std::cout << "3. Running in a container without TUN support" << std::endl;
        std::cout << std::endl;
        std::cout << "The network stack will run in simulation mode using MockInterface." << std::endl;
    }

    // 加载配置
    StackConfig config;
    ConfigParser parser;
    if (!parser.parse_file("stack_config.conf", config)) {
        LOG_ERROR("Failed to load configuration");
        std::cout << "ERROR: Failed to load configuration file 'stack_config.conf'" << std::endl;
        std::cout << "Please ensure the file exists and is readable." << std::endl;
        return 1;
    }
    std::cout << "Configuration loaded successfully" << std::endl;

    // 初始化网络栈
    auto& stack = StackManager::instance();
    std::unique_ptr<NetworkInterface> interface;
    
    if (tun_available) {
        std::cout << "Using TUN interface..." << std::endl;
        interface = std::make_unique<TunInterface>();
    } else {
        std::cout << "Using Mock interface..." << std::endl;
        interface = std::make_unique<MockInterface>();
    }
    
    if (!stack.initialize(std::move(interface))) {
        LOG_ERROR("Failed to initialize network stack");
        std::cout << "ERROR: Failed to initialize network stack" << std::endl;
        std::cout << "This may be due to interface initialization failure." << std::endl;
        std::cout << "The program will exit." << std::endl;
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
