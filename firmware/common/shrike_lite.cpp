#include "shrike_lite.hpp"

#include "hardware/gpio.h"
#include "hardware/spi.h"
#include "pico/stdlib.h"

namespace shrike_lite {
namespace {

spi_inst_t* const kFpgaSpi = spi0;

constexpr std::uint32_t kPowerOffSettleMs = 500;
constexpr std::uint32_t kChipSelectLowMs = 100;
constexpr std::uint32_t kWakeSettleMs = 100;
constexpr std::uint32_t kChipSelectHighMs = 2;
constexpr std::uint32_t kPostConfigSettleMs = 100;

void configure_output_pin(std::uint32_t pin, bool initial_level) {
    gpio_init(pin);
    gpio_set_dir(pin, GPIO_OUT);
    gpio_put(pin, initial_level);
}

}  // namespace

void init_status_led() {
    configure_output_pin(kMcuLedPin, false);
}

void set_status_led(bool on) {
    gpio_put(kMcuLedPin, on);
}

bool load_fpga(const std::uint8_t* bitstream,
               std::size_t size,
               std::uint32_t spi_hz) {
    if (bitstream == nullptr || size == 0) {
        return false;
    }

    // SPI0 is fixed to the Shrike-lite FPGA configuration pins.
    spi_init(kFpgaSpi, spi_hz);
    gpio_set_function(kFpgaSckPin, GPIO_FUNC_SPI);
    gpio_set_function(kFpgaMosiPin, GPIO_FUNC_SPI);
    gpio_set_function(kFpgaMisoPin, GPIO_FUNC_SPI);

    configure_output_pin(kFpgaCsPin, true);
    configure_output_pin(kFpgaEnPin, false);
    configure_output_pin(kFpgaPwrPin, false);

    // Sequence mirrors the vendor ShrikeFlash library and the official RP2040
    // example: power down, wake with CS asserted, then stream one frame.
    gpio_put(kFpgaPwrPin, false);
    gpio_put(kFpgaEnPin, false);
    sleep_ms(kPowerOffSettleMs);

    gpio_put(kFpgaCsPin, false);
    sleep_ms(kChipSelectLowMs);

    gpio_put(kFpgaEnPin, true);
    gpio_put(kFpgaPwrPin, true);
    sleep_ms(kWakeSettleMs);

    gpio_put(kFpgaCsPin, true);
    sleep_ms(kChipSelectHighMs);

    gpio_put(kFpgaCsPin, false);
    spi_write_blocking(kFpgaSpi, bitstream, size);
    gpio_put(kFpgaCsPin, true);

    sleep_ms(kPostConfigSettleMs);
    return true;
}

}  // namespace shrike_lite
