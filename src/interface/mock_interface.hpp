#pragma once
#include "network_interface.hpp"
#include <vector>
#include <queue>
#include <mutex>
#include <thread>
#include <atomic>

namespace lwip {

class MockInterface : public NetworkInterface {
public:
    MockInterface();
    ~MockInterface() override;
    
    bool init() override;
    bool send_frame(const std::vector<uint8_t>& data) override;
    bool receive_frame(std::vector<uint8_t>& data) override;
    uint64_t get_mac_address() const override { return 0x0011223344556677; }
    void set_mac_address(uint64_t mac) override { (void)mac; }
    bool start() override;
    void shutdown() override;

private:
    void simulation_thread();
    
    std::queue<std::vector<uint8_t>> send_queue_;
    std::queue<std::vector<uint8_t>> receive_queue_;
    std::mutex send_mutex_;
    std::mutex receive_mutex_;
    std::thread sim_thread_;
    std::atomic<bool> running_{false};
};

} // namespace lwip