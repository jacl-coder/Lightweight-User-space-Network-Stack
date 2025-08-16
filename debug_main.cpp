#include <iostream>
#include <string>
#include <cstring>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <net/if.h>
#include <linux/if_tun.h>

int main() {
    std::cout << "=== Network Stack Debug ===" << std::endl;
    
    // 测试1: 检查权限
    std::cout << "1. Checking permissions..." << std::endl;
    if (geteuid() != 0) {
        std::cout << "   WARNING: Not running as root. TUN device creation may fail." << std::endl;
    } else {
        std::cout << "   Running as root - OK" << std::endl;
    }
    
    // 测试2: 检查TUN设备文件
    std::cout << "2. Checking /dev/net/tun..." << std::endl;
    int fd = open("/dev/net/tun", O_RDWR);
    if (fd < 0) {
        std::cout << "   ERROR: Cannot open /dev/net/tun: " << strerror(errno) << std::endl;
        return 1;
    } else {
        std::cout << "   /dev/net/tun opened successfully" << std::endl;
        close(fd);
    }
    
    // 测试3: 尝试创建TUN接口
    std::cout << "3. Attempting to create TUN interface..." << std::endl;
    fd = open("/dev/net/tun", O_RDWR);
    if (fd < 0) {
        std::cout << "   ERROR: Cannot open /dev/net/tun" << std::endl;
        return 1;
    }
    
    struct ifreq ifr;
    memset(&ifr, 0, sizeof(ifr));
    strncpy(ifr.ifr_name, "tun0", IFNAMSIZ - 1);
    ifr.ifr_flags = IFF_TUN | IFF_NO_PI;
    
    if (ioctl(fd, TUNSETIFF, &ifr) < 0) {
        std::cout << "   ERROR: Failed to create TUN interface: " << strerror(errno) << std::endl;
        close(fd);
        return 1;
    } else {
        std::cout << "   TUN interface created successfully: " << ifr.ifr_name << std::endl;
    }
    
    close(fd);
    
    // 测试4: 检查配置文件
    std::cout << "4. Checking configuration file..." << std::endl;
    FILE* config_file = fopen("stack_config.conf", "r");
    if (!config_file) {
        std::cout << "   ERROR: Cannot open stack_config.conf: " << strerror(errno) << std::endl;
        return 1;
    } else {
        std::cout << "   Configuration file opened successfully" << std::endl;
        fclose(config_file);
    }
    
    std::cout << "=== All basic checks passed ===" << std::endl;
    std::cout << "Press Enter to continue..." << std::endl;
    std::cin.get();
    
    return 0;
}