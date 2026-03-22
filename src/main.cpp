#include "OutInfo.h"
#include "SystemInfo.h"
#include "version.h"
#include <iostream>
#include <cstring>

void print_version() {
    std::cout << "UltraFetch version " << ULTRAFETCH_VERSION << std::endl;
    std::cout << "Ultrakill style system information fetcher" << std::endl;
    std::cout << "License: MIT" << std::endl;
}

void print_help() {
    std::cout << "UltraFetch - System information fetcher in Ultrakill style" << std::endl;
    std::cout << std::endl;
    std::cout << "Usage: ultrafetch [OPTIONS]" << std::endl;
    std::cout << std::endl;
    std::cout << "Options:" << std::endl;
    std::cout << "  -h, --help      Show this help message" << std::endl;
    std::cout << "  -v, --version   Show version information" << std::endl;
    std::cout << "  --no-animation  Disable text animation" << std::endl;
    std::cout << "  --no-color      Disable colored output" << std::endl;
    std::cout << "  --speed <ms>    Set animation speed in milliseconds (default: 30)" << std::endl;
    std::cout << std::endl;
    std::cout << "Examples:" << std::endl;
    std::cout << "  ultrafetch               # Run with default settings" << std::endl;
    std::cout << "  ultrafetch --no-animation # Run without animation" << std::endl;
    std::cout << "  ultrafetch --speed 50    # Run with slower animation" << std::endl;
    std::cout << std::endl;
}

int main(int argc, char* argv[]) {
    // Парсинг аргументов командной строки
    bool no_animation = false;
    bool no_color = false;
    int speed = 30;
    
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            print_help();
            return 0;
        } else if (strcmp(argv[i], "-v") == 0 || strcmp(argv[i], "--version") == 0) {
            print_version();
            return 0;
        } else if (strcmp(argv[i], "--no-animation") == 0) {
            no_animation = true;
        } else if (strcmp(argv[i], "--no-color") == 0) {
            no_color = true;
        } else if (strcmp(argv[i], "--speed") == 0 && i + 1 < argc) {
            speed = std::stoi(argv[++i]);
        }
    }
    OutInfo::clear_screen();
    
    SystemInfo::Info sys_info;
    SystemInfo::collect_all(sys_info);
    
    OutInfo::set_color("\033[31m");
    OutInfo::println_animated("▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓", 10, 100);
    OutInfo::reset_color();
    
    OutInfo::sleep_ms_(400);
    
    OutInfo::set_color("\033[31m\033[1m");
    OutInfo::println_animated("▶ SYSTEM ANALYSIS ◀", 80, 300);
    OutInfo::reset_color();
    
    OutInfo::sleep_ms_(300);
    
    OutInfo::set_color("\033[33m"); // Желтый для ключей
    OutInfo::print_animated("▸ CORE.IDENTITY:        ", 25, 500);
    OutInfo::reset_color();
    OutInfo::set_color("\033[37m"); // Белый для значений
    OutInfo::println_animated(sys_info.os, 0, 500);
    OutInfo::reset_color();
    
    OutInfo::set_color("\033[33m");
    OutInfo::print_animated("▸ KERNEL.VERSION:       ", 25, 500);
    OutInfo::reset_color();
    OutInfo::set_color("\033[37m");
    OutInfo::println_animated(sys_info.kernel, 0, 500);
    OutInfo::reset_color();
    
    OutInfo::set_color("\033[33m");
    OutInfo::print_animated("▸ HOST.SPEC:            ", 25, 500);
    OutInfo::reset_color();
    OutInfo::set_color("\033[37m");
    OutInfo::println_animated(sys_info.hostname, 0, 500);
    OutInfo::reset_color();
    
    OutInfo::sleep_ms_(500);
    
    OutInfo::set_color("\033[31m\033[1m");
    OutInfo::println_animated("\n▶ TERMINAL INTERFACE ◀", 80, 500);
    OutInfo::reset_color();
    
    OutInfo::set_color("\033[33m");
    OutInfo::print_animated("▸ SHELL.DAEMON:         ", 25, 500);
    OutInfo::reset_color();
    OutInfo::set_color("\033[37m");
    OutInfo::println_animated(sys_info.shell, 0, 500);
    OutInfo::reset_color();
    
    OutInfo::set_color("\033[33m");
    OutInfo::print_animated("▸ TERMINAL.LINK:        ", 25, 500);
    OutInfo::reset_color();
    OutInfo::set_color("\033[37m");
    OutInfo::println_animated(sys_info.terminal, 0, 500);
    OutInfo::reset_color();
    
    if (!sys_info.desktop.empty() && sys_info.desktop != "None (WM)") {
        OutInfo::set_color("\033[33m");
        OutInfo::print_animated("▸ DESKTOP.ENV:          ", 25, 500);
        OutInfo::reset_color();
        OutInfo::set_color("\033[37m");
        OutInfo::println_animated(sys_info.desktop, 0, 500);
        OutInfo::reset_color();
    }
    
    OutInfo::sleep_ms_(500);
    
    OutInfo::set_color("\033[31m\033[1m");
    OutInfo::println_animated("\n▶ HARDWARE SCAN ◀", 80, 500);
    OutInfo::reset_color();
    
    OutInfo::set_color("\033[33m");
    OutInfo::print_animated("▸ CPU.PROCESSOR:        ", 25, 500);
    OutInfo::reset_color();
    OutInfo::set_color("\033[37m");
    std::string cpu_short = sys_info.cpu_model;
    if (cpu_short.length() > 45) {
        cpu_short = cpu_short.substr(0, 42) + "...";
    }
    OutInfo::println_animated(cpu_short, 0, 500);
    OutInfo::reset_color();
    
    OutInfo::set_color("\033[33m");
    OutInfo::print_animated("▸ CPU.CORES:            ", 25, 500);
    OutInfo::reset_color();
    OutInfo::set_color("\033[37m");
    OutInfo::println_animated(std::to_string(sys_info.cpu_cores) + " cores", 0, 500);
    OutInfo::reset_color();
    
    if (sys_info.cpu_temp.has_value()) {
        int temp = static_cast<int>(sys_info.cpu_temp.value());
        OutInfo::set_color("\033[33m");
        OutInfo::print_animated("▸ CPU.THERMAL:          ", 25, 500);
        OutInfo::reset_color();
        
        if (temp >= 80) {
            OutInfo::set_color("\033[31m"); // Красный - опасно
        } else if (temp >= 60) {
            OutInfo::set_color("\033[33m"); // Желтый - тепло
        } else {
            OutInfo::set_color("\033[32m"); // Зеленый - норма
        }
        OutInfo::println_animated(std::to_string(temp) + "°C", 0, 500);
        OutInfo::reset_color();
    }
    
    OutInfo::set_color("\033[33m");
    OutInfo::print_animated("▸ RAM.ALLOCATION:       ", 25, 500);
    OutInfo::reset_color();
    OutInfo::set_color("\033[37m");
    
    int ram_percent = (sys_info.ram_used * 100) / sys_info.ram_total;
    std::string ram_color;
    if (ram_percent >= 80) ram_color = "\033[31m";
    else if (ram_percent >= 60) ram_color = "\033[33m";
    else ram_color = "\033[32m";
    
    OutInfo::set_color(ram_color);
    OutInfo::print_animated(std::to_string(ram_percent) + "% ", 0, 500);
    OutInfo::reset_color();
    OutInfo::set_color("\033[37m");
    OutInfo::println_animated("[" + std::to_string(sys_info.ram_used) + " MiB / " + 
                              std::to_string(sys_info.ram_total) + " MiB]", 0);
    OutInfo::reset_color();
    
    OutInfo::sleep_ms_(500);
    
    OutInfo::set_color("\033[31m\033[1m");
    OutInfo::println_animated("\n▶ SYSTEM STATISTICS ◀", 80, 500);
    OutInfo::reset_color();
    
    OutInfo::set_color("\033[33m");
    OutInfo::print_animated("▸ UPTIME.STATUS:        ", 25, 500);
    OutInfo::reset_color();
    OutInfo::set_color("\033[37m");
    OutInfo::println_animated(sys_info.uptime, 0, 500);
    OutInfo::reset_color();
    
    OutInfo::set_color("\033[33m");
    OutInfo::print_animated("▸ PACKAGES.COUNT:       ", 25, 500);
    OutInfo::reset_color();
    OutInfo::set_color("\033[37m");
    std::string packages_str = std::to_string(sys_info.packages_pacman) + " (pacman)";

    OutInfo::println_animated(packages_str, 0, 500);
    OutInfo::reset_color();
    
    OutInfo::sleep_ms_(400);
    
    OutInfo::set_color("\033[31m");
    OutInfo::println_animated("\n▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓", 10);
    OutInfo::reset_color();
    
    OutInfo::sleep_ms_(300);
    
    OutInfo::set_color("\033[32m");
    OutInfo::println_animated("\n>> Mankind is dead. <<", 50, 500);
    OutInfo::println_animated(">> Blood is fuel. <<", 50, 500);
    OutInfo::println_animated(">> Hell is full. <<", 50, 500);
    OutInfo::reset_color();
    
    OutInfo::sleep_ms_(500);
    
    return 0;
}