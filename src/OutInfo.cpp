#include "OutInfo.h"
#include <iostream>
#include <thread>
#include <chrono>

namespace OutInfo {
    void sleep_ms_(int milliseconds) {
        std::this_thread::sleep_for(std::chrono::milliseconds(milliseconds));
    }

    void print_animated(const std::string& text, int delay_ms, int pre_delay_ms) {
        if (pre_delay_ms > 0) {
            sleep_ms_(pre_delay_ms);
        }
        
        for (char c : text) {
            std::cout << c << std::flush;
            if (delay_ms > 0) {
                sleep_ms_(delay_ms);
            }
        }
    }

    void print_instant(const std::string& text) {
        std::cout << text << std::flush;
    }

    void println_animated(const std::string& text, int delay_ms, int pre_delay_ms) {
        print_animated(text, delay_ms, pre_delay_ms);
        std::cout << std::endl;
    }

    void println_instant(const std::string& text) {
        std::cout << text << std::endl;
    }

    void clear_screen() {
        std::cout << "\033[2J\033[1;1H" << std::flush;
    }

    void set_color(const std::string& color_code) {
        std::cout << color_code << std::flush;
    }

    void reset_color() {
        std::cout << "\033[0m" << std::flush;
    }
}