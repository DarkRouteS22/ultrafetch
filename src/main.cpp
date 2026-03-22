#include "OutInfo.h"

int main() {
    OutInfo::clear_screen();
    
    OutInfo::println_animated("  ULTRAFETCH", 100, 500);
    OutInfo::print_animated("  fetch version: ", 100, 1000);
    OutInfo::sleep_ms_(500);
    OutInfo::println_instant("1.0");
    OutInfo::sleep_ms_(500);

    OutInfo::println_animated("  SYSTEM SCAN INITIALIZED", 30, 200);

    OutInfo::println_instant("----------------------------------------");

    OutInfo::sleep_ms_(1000);
    OutInfo::set_color("\033[31m");
    OutInfo::print_animated("  > ", 50);
    OutInfo::reset_color();

    OutInfo::println_animated("LOADING SYSTEM INFORMATION", 30);
    
    OutInfo::sleep_ms_(1500);
    
    OutInfo::print_animated("  OS: ", 10);
    OutInfo::println_animated("Arch Linux", 15, 500);

    OutInfo::sleep_ms_(1000);
    OutInfo::println_instant("  WORK In PROGRESS");
    OutInfo::sleep_ms_(1000);

    return 0;
}