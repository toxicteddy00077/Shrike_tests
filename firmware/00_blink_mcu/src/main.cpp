#include <cstdint>

#include "hardware/gpio.h"
#include "pico/stdlib.h"

int main() {
    constexpr std::uint32_t kMcuLedPin = 4;  // Shrike-lite RP2040 user LED

    gpio_init(kMcuLedPin);
    gpio_set_dir(kMcuLedPin, GPIO_OUT);

    while (true) {
        gpio_xor_mask(1u << kMcuLedPin);
        sleep_ms(500);
    }
}
