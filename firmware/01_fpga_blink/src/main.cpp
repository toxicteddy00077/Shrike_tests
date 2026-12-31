#include <cstdint>
#include <cstdio>

#include "pico/bootrom.h"
#include "pico/stdio.h"
#include "pico/stdio_usb.h"
#include "pico/stdlib.h"

#include "fpga_bitstream.hpp"
#include "shrike_lite.hpp"

namespace {

void wait_briefly_for_usb_host() {
    constexpr std::uint32_t kTimeoutMs = 1500;
    for (std::uint32_t waited = 0; waited < kTimeoutMs; waited += 10) {
        if (stdio_usb_connected()) {
            return;
        }
        sleep_ms(10);
    }
}

}  // namespace

int main() {
    stdio_init_all();

    shrike_lite::init_status_led();
    shrike_lite::set_status_led(true);

    // Give a terminal a short chance to connect, but never block the FPGA test
    // on the USB console.
    wait_briefly_for_usb_host();
    std::printf("\nShrike-lite FPGA blink test\n");
    std::printf("Embedded bitstream: %u bytes\n",
                static_cast<unsigned>(
                    shrike_lite::generated::kFpgaBitstreamSize));
    std::printf("Sending bitstream at %u Hz...\n",
                static_cast<unsigned>(shrike_lite::kFpgaConfigSpiHz));

    const bool configured = shrike_lite::load_fpga(
        shrike_lite::generated::kFpgaBitstream,
        shrike_lite::generated::kFpgaBitstreamSize);

    if (configured) {
        std::printf("Bitstream sent. The FPGA LED should be blinking.\n");
    } else {
        std::printf("FPGA configuration failed: invalid bitstream.\n");
    }

    bool led_on = true;
    const std::uint32_t heartbeat_ms = configured ? 500 : 100;
    while (true) {
        shrike_lite::set_status_led(led_on);
        led_on = !led_on;

        // Poll USB serial while waiting for the next heartbeat. Sending 'b'
        // reboots into the ROM UF2 bootloader without needing the BOOT button.
        for (std::uint32_t elapsed = 0; elapsed < heartbeat_ms; elapsed += 10) {
            const int c = getchar_timeout_us(0);
            if (c == 'b' || c == 'B') {
                std::printf("\nEntering USB bootloader (RPI-RP2)...\n");
                std::fflush(stdout);
                sleep_ms(50);
                reset_usb_boot(0, 0);
            }
            sleep_ms(10);
        }
    }
}
