#ifndef ULTRAFETCH_OUTINFO_H_
#define ULTRAFETCH_OUTINFO_H_

#include <string>

namespace OutInfo {

    void print_animated(const std::string& text, int delay_ms = 50, int pre_delay_ms = 0);
    void print_instant(const std::string& text);

    void println_animated(const std::string& text, int delay_ms = 50, int pre_delay_ms = 0);
    void println_instant(const std::string& text);

    void clear_screen();

    void set_color(const std::string& color_code);
    void reset_color();

    void sleep_ms_(int milliseconds);
}
#endif // ULTRAFETCH_OUTINFO_H_