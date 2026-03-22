#include "SystemInfo.h"
#include <fstream>
#include <sstream>
#include <cstring>
#include <unistd.h>
#include <sys/utsname.h>
#include <cstdlib>
#include <array>
#include <cstdio>

namespace SystemInfo {

    // Вспомогательные функции
    std::string read_file(const std::string& path) {
        std::ifstream file(path);
        if (!file.is_open()) return "";
        std::stringstream buffer;
        buffer << file.rdbuf();
        return buffer.str();
    }
    
    std::string exec_command(const std::string& cmd) {
        std::array<char, 128> buffer;
        std::string result;
        
        // Исправляем использование unique_ptr
        FILE* pipe = popen(cmd.c_str(), "r");
        if (!pipe) return "";
        
        while (fgets(buffer.data(), buffer.size(), pipe) != nullptr) {
            result += buffer.data();
        }
        
        pclose(pipe);
        
        // Удаляем последний перенос строки
        if (!result.empty() && result.back() == '\n') {
            result.pop_back();
        }
        return result;
    }
    
    int exec_command_int(const std::string& cmd) {
        std::string result = exec_command(cmd);
        if (result.empty()) return 0;
        try {
            return std::stoi(result);
        } catch (...) {
            return 0;
        }
    }
    
    long parse_mem_value(const std::string& line) {
        std::stringstream ss(line);
        std::string label;
        long value;
        ss >> label >> value;
        return value / 1024; // Конвертируем в MB
    }
    
    std::string format_uptime(double seconds) {
        int days = static_cast<int>(seconds) / 86400;
        int hours = (static_cast<int>(seconds) % 86400) / 3600;
        int minutes = (static_cast<int>(seconds) % 3600) / 60;
        
        if (days > 0) {
            return std::to_string(days) + "d " + 
                   std::to_string(hours) + "h " + 
                   std::to_string(minutes) + "m";
        } else if (hours > 0) {
            return std::to_string(hours) + "h " + 
                   std::to_string(minutes) + "m";
        } else {
            return std::to_string(minutes) + "m";
        }
    }
    
    // Основная функция сбора всей информации
    void collect_all(Info& info) {
        collect_os_info(info);
        collect_kernel_info(info);
        collect_hostname(info);
        collect_shell_info(info);
        collect_terminal_info(info);
        collect_desktop_info(info);
        collect_cpu_info(info);
        collect_ram_info(info);
        collect_gpu_info(info);
        collect_uptime(info);
        collect_packages(info);
        collect_cpu_temp(info);
        collect_resolution(info);
    }
    
    // Реализация отдельных функций
    void collect_os_info(Info& info) {
        std::string os_release = read_file("/etc/os-release");
        std::stringstream ss(os_release);
        std::string line;
        
        while (std::getline(ss, line)) {
            if (line.find("PRETTY_NAME=") != std::string::npos) {
                size_t start = line.find('"');
                size_t end = line.rfind('"');
                if (start != std::string::npos && end != std::string::npos) {
                    info.os = line.substr(start + 1, end - start - 1);
                }
                break;
            }
        }
        
        if (info.os.empty()) {
            info.os = "Arch Linux";
        }
    }
    
    void collect_kernel_info(Info& info) {
        struct utsname buffer;
        if (uname(&buffer) == 0) {
            info.kernel = buffer.release;
        } else {
            info.kernel = "Unknown";
        }
    }
    
    void collect_hostname(Info& info) {
        char hostname[256];
        if (gethostname(hostname, sizeof(hostname)) == 0) {
            info.hostname = hostname;
        } else {
            info.hostname = "Unknown";
        }
    }
    
    void collect_shell_info(Info& info) {
        const char* shell_path = getenv("SHELL");
        if (shell_path) {
            std::string shell_str(shell_path);
            size_t pos = shell_str.find_last_of("/");
            if (pos != std::string::npos) {
                info.shell = shell_str.substr(pos + 1);
            } else {
                info.shell = shell_str;
            }
        } else {
            info.shell = "Unknown";
        }
    }
    
    void collect_terminal_info(Info& info) {
        const char* term = getenv("TERM");
        if (term) {
            info.terminal = term;
        } else {
            info.terminal = "Unknown";
        }
    }
    
    void collect_desktop_info(Info& info) {
        const char* xdg_current = getenv("XDG_CURRENT_DESKTOP");
        const char* desktop_session = getenv("DESKTOP_SESSION");
        
        if (xdg_current) {
            info.desktop = xdg_current;
        } else if (desktop_session) {
            info.desktop = desktop_session;
        } else {
            info.desktop = "None (WM)";
        }
        
        // Убираем возможные дублирования
        if (info.desktop.find(":") != std::string::npos) {
            info.desktop = info.desktop.substr(0, info.desktop.find(":"));
        }
    }
    
    void collect_cpu_info(Info& info) {
        std::string cpuinfo = read_file("/proc/cpuinfo");
        std::stringstream ss(cpuinfo);
        std::string line;
        
        bool model_found = false;
        int cores = 0;
        
        while (std::getline(ss, line)) {
            if (line.find("model name") != std::string::npos && !model_found) {
                size_t pos = line.find(":");
                if (pos != std::string::npos) {
                    info.cpu_model = line.substr(pos + 2);
                    // Чистим лишние пробелы
                    while (!info.cpu_model.empty() && info.cpu_model.front() == ' ') {
                        info.cpu_model.erase(0, 1);
                    }
                    model_found = true;
                }
            }
            
            if (line.find("processor") != std::string::npos) {
                cores++;
            }
        }
        
        info.cpu_cores = cores;
        
        if (info.cpu_model.empty()) {
            info.cpu_model = "Unknown CPU";
        }
    }
    
    void collect_ram_info(Info& info) {
        std::string meminfo = read_file("/proc/meminfo");
        std::stringstream ss(meminfo);
        std::string line;
        
        info.ram_total = 0;
        info.ram_used = 0;
        info.ram_free = 0;
        
        while (std::getline(ss, line)) {
            if (line.find("MemTotal:") != std::string::npos) {
                info.ram_total = parse_mem_value(line);
            } else if (line.find("MemAvailable:") != std::string::npos) {
                long available = parse_mem_value(line);
                if (info.ram_total > 0) {
                    info.ram_used = info.ram_total - available;
                    info.ram_free = available;
                }
            }
        }
    }
    
    void collect_gpu_info(Info& info) {
        // Пробуем получить через lspci
        std::string lspci_output = exec_command("lspci | grep -i 'vga\\|3d\\|display'");
        std::stringstream ss(lspci_output);
        std::string line;
        
        info.gpus.clear();
        
        while (std::getline(ss, line)) {
            size_t colon = line.find(':');
            if (colon != std::string::npos) {
                std::string gpu = line.substr(colon + 2);
                // Чистим от лишнего
                size_t rev_pos = gpu.find("(rev");
                if (rev_pos != std::string::npos) {
                    gpu = gpu.substr(0, rev_pos);
                }
                // Убираем пробелы в конце
                while (!gpu.empty() && gpu.back() == ' ') {
                    gpu.pop_back();
                }
                if (!gpu.empty()) {
                    info.gpus.push_back(gpu);
                }
            }
        }
        
        if (info.gpus.empty()) {
            info.gpus.push_back("Unknown GPU");
        }
    }
    
    void collect_uptime(Info& info) {
        std::string uptime_str = read_file("/proc/uptime");
        std::stringstream ss(uptime_str);
        double uptime_seconds;
        
        if (ss >> uptime_seconds) {
            info.uptime = format_uptime(uptime_seconds);
        } else {
            info.uptime = "Unknown";
        }
    }
    
    void collect_packages(Info& info) {
        // Подсчет пакетов pacman
        info.packages_pacman = exec_command_int("pacman -Q 2>/dev/null | wc -l");
        
        // Подсчет AUR пакетов (если установлен yay или paru)
        std::string aur_cmd = "command -v yay >/dev/null 2>&1 && yay -Q 2>/dev/null | wc -l || "
                              "command -v paru >/dev/null 2>&1 && paru -Q 2>/dev/null | wc -l || "
                              "echo 0";
        info.packages_aur = exec_command_int(aur_cmd);
    }
    
    void collect_cpu_temp(Info& info) {
        // Пробуем разные пути для температуры CPU
        std::vector<std::string> temp_paths = {
            "/sys/class/thermal/thermal_zone0/temp",
            "/sys/class/hwmon/hwmon0/temp1_input",
            "/sys/class/hwmon/hwmon1/temp1_input"
        };
        
        info.cpu_temp.reset(); // Сбрасываем значение
        
        for (const auto& path : temp_paths) {
            std::ifstream temp_file(path);
            int temp_millicelsius;
            if (temp_file >> temp_millicelsius) {
                info.cpu_temp = temp_millicelsius / 1000.0;
                break;
            }
        }
    }
    
    void collect_resolution(Info& info) {
        // Пробуем получить разрешение через xrandr
        std::string xrandr_output = exec_command("xrandr 2>/dev/null | grep '*' | head -n1");
        if (!xrandr_output.empty()) {
            size_t space = xrandr_output.find(' ');
            if (space != std::string::npos) {
                info.resolution = xrandr_output.substr(0, space);
            } else {
                info.resolution = xrandr_output;
            }
        } else {
            info.resolution = "Unknown";
        }
    }
}