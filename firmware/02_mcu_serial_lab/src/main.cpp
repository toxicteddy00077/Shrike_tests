// Lesson 1: MCU C++ — GPIO output, non-blocking timing, and USB serial input.
//
// The FPGA still runs the reference LED blink so the board stays in a known
// working state; this lesson's code controls the RP2040 (MCU) LED.

#include <cstdint>
#include <cstdio>

#include "pico/bootrom.h"
#include "pico/stdio.h"
#include "pico/stdio_usb.h"
#include "pico/stdlib.h"
#include "pico/time.h"

#include "fpga_bitstream.hpp"
#include "shrike_lite.hpp"

namespace {

enum class LedMode : std::uint8_t {
    kOff,
    kOn,
    kBlink,
};

struct LedController {
    LedMode mode = LedMode::kBlink;
    std::uint32_t blink_period_ms = 500;
    bool on = false;
    std::uint32_t last_toggle_ms = 0;

    void set_mode(LedMode new_mode, std::uint32_t now_ms) {
        mode = new_mode;
        on = false;
        last_toggle_ms = now_ms;
        shrike_lite::set_status_led(false);
    }

    void update(std::uint32_t now_ms) {
        switch (mode) {
            case LedMode::kOff:
                if (on) {
                    on = false;
                    shrike_lite::set_status_led(false);
                }
                break;

            case LedMode::kOn:
                if (!on) {
                    on = true;
                    shrike_lite::set_status_led(true);
                }
                break;

            case LedMode::kBlink:
                if (static_cast<std::uint32_t>(now_ms - last_toggle_ms) >=
                    blink_period_ms) {
                    last_toggle_ms = now_ms;
                    on = !on;
                    shrike_lite::set_status_led(on);
                }
                break;
        }
    }
};

void print_help() {
    std::printf(
        "\nCommands:\n"
        "  0  MCU LED off\n"
        "  1  MCU LED on\n"
        "  s  slow blink (500 ms)\n"
        "  f  fast blink (100 ms)\n"
        "  b  reboot into USB bootloader (RPI-RP2)\n"
        "  h  show this help\n"
        "> ");
    std::fflush(stdout);
}

void wait_briefly_for_usb() {
    constexpr std::uint32_t kTimeoutMs = 1500;
    for (std::uint32_t waited = 0; waited < kTimeoutMs; waited += 10) {
        if (stdio_usb_connected()) {
            return;
        }
        sleep_ms(10);
    }
}

void reboot_to_bootloader() {
    std::printf("\nRebooting into USB bootloader (RPI-RP2)...\n");
    std::fflush(stdout);
    sleep_ms(50);
    reset_usb_boot(0, 0);
}

void handle_command(int c, LedController& led, std::uint32_t now_ms) {
    switch (c) {
        case '0':
            led.set_mode(LedMode::kOff, now_ms);
            std::printf("MCU LED: off\n> ");
            break;

        case '1':
            led.set_mode(LedMode::kOn, now_ms);
            std::printf("MCU LED: on\n> ");
            break;

        case 's':
            led.blink_period_ms = 500;
            led.set_mode(LedMode::kBlink, now_ms);
            std::printf("MCU LED: slow blink (500 ms)\n> ");
            break;

        case 'f':
            led.blink_period_ms = 100;
            led.set_mode(LedMode::kBlink, now_ms);
            std::printf("MCU LED: fast blink (100 ms)\n> ");
            break;

        case 'b':
        case 'B':
            reboot_to_bootloader();
            return;

        case 'h':
        case 'H':
        case '?':
            print_help();
            return;

        case '\r':
        case '\n':
            return;

        default:
            std::printf("Unknown command (0x%02X). Press h for help.\n> ",
                        static_cast<unsigned>(c));
            break;
    }
    std::fflush(stdout);
}

}  // namespace

int main() {
    stdio_init_all();
    shrike_lite::init_status_led();
    shrike_lite::set_status_led(false);

    wait_briefly_for_usb();

    std::printf("\nShrike-lite MCU serial lab\n");
    const bool fpga_ok = shrike_lite::load_fpga(
        shrike_lite::generated::kFpgaBitstream,
        shrike_lite::generated::kFpgaBitstreamSize);
    std::printf("FPGA reference bitstream: %s (%u bytes)\n",
                fpga_ok ? "loaded" : "FAILED",
                static_cast<unsigned>(
                    shrike_lite::generated::kFpgaBitstreamSize));
    print_help();

    LedController led;
    led.set_mode(LedMode::kBlink, to_ms_since_boot(get_absolute_time()));

    while (true) {
        const std::uint32_t now_ms = to_ms_since_boot(get_absolute_time());
        led.update(now_ms);

        const int c = getchar_timeout_us(0);
        if (c != PICO_ERROR_TIMEOUT) {
            handle_command(c, led, now_ms);
        }

        sleep_ms(1);
    }
}
