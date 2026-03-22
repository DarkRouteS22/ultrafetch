#ifndef ULTRAFETCH_SYSTEMINFO_H_
#define ULTRAFETCH_SYSTEMINFO_H_

#include <string>
#include <vector>
#include <optional>

namespace SystemInfo {
    // Структура для хранения информации
    struct Info {
        // OS
        std::string os;
        std::string kernel;
        std::string hostname;
        
        // Shell & Terminal
        std::string shell;
        std::string terminal;
        std::string desktop;
        
        // CPU
        std::string cpu_model;
        int cpu_cores;
        std::optional<double> cpu_temp;
        
        // RAM (в MB)
        long ram_total;
        long ram_used;
        long ram_free;
        
        // GPU
        std::vector<std::string> gpus;
        
        // System
        std::string uptime;
        int packages_pacman;
        int packages_aur;
        
        // Дополнительно
        std::string resolution;
        std::string de;
    };
    
    // Основные функции
    void collect_all(Info& info);
    
    // Отдельные функции сбора
    void collect_os_info(Info& info);
    void collect_kernel_info(Info& info);
    void collect_hostname(Info& info);
    void collect_shell_info(Info& info);
    void collect_terminal_info(Info& info);
    void collect_desktop_info(Info& info);
    void collect_cpu_info(Info& info);
    void collect_ram_info(Info& info);
    void collect_gpu_info(Info& info);
    void collect_uptime(Info& info);
    void collect_packages(Info& info);
    void collect_cpu_temp(Info& info);
    void collect_resolution(Info& info);
    
    // Вспомогательные функции
    std::string read_file(const std::string& path);
    std::string exec_command(const std::string& cmd);
    int exec_command_int(const std::string& cmd);
    long parse_mem_value(const std::string& line);
    std::string format_uptime(double seconds);
}

#endif // ULTRAFETCH_SYSTEMINFO_H_