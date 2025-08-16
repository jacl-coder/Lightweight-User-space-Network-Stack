#include "mock_interface.hpp"
#include "../utils/logger.hpp"
#include <chrono>
#include <random>

namespace lwip {

MockInterface::MockInterface() {
    LOG_INFO("MockInterface created");
}

MockInterface::~MockInterface() {
    shutdown();
}

bool MockInterface::init() {
    LOG_INFO("MockInterface initialized");
    return true;
}

bool MockInterface::send_frame(const std::vector<uint8_t>& data) {
    std::lock_guard<std::mutex> lock(send_mutex_);
    send_queue_.push(data);
    LOG_DEBUG("MockInterface sent frame of size: " + std::to_string(data.size()));
    return true;
}

bool MockInterface::receive_frame(std::vector<uint8_t>& data) {
    std::lock_guard<std::mutex> lock(receive_mutex_);
    if (receive_queue_.empty()) {
        return false;
    }
    
    data = receive_queue_.front();
    receive_queue_.pop();
    LOG_DEBUG("MockInterface received frame of size: " + std::to_string(data.size()));
    return true;
}

bool MockInterface::start() {
    running_ = true;
    sim_thread_ = std::thread(&MockInterface::simulation_thread, this);
    LOG_INFO("MockInterface started");
    return true;
}

void MockInterface::shutdown() {
    running_ = false;
    if (sim_thread_.joinable()) {
        sim_thread_.join();
    }
    LOG_INFO("MockInterface shutdown");
}

void MockInterface::simulation_thread() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(1000, 5000); // 1-5秒间隔
    
    while (running_) {
        // 模拟网络活动
        std::this_thread::sleep_for(std::chrono::milliseconds(dis(gen)));
        
        // 生成一些模拟的网络数据包
        std::vector<uint8_t> mock_packet = {
            0x45, 0x00, 0x00, 0x28, 0x00, 0x00, 0x40, 0x00,
            0x40, 0x06, 0x00, 0x00, 0xC0, 0xA8, 0x01, 0x01,
            0xC0, 0xA8, 0x01, 0x02, 0x12, 0x34, 0x56, 0x78,
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            0x50, 0x10, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00
        };
        
        std::lock_guard<std::mutex> lock(receive_mutex_);
        receive_queue_.push(mock_packet);
    }
}

} // namespace lwip