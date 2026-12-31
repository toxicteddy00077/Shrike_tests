#pragma once

#include <cstddef>
#include <cstdint>

namespace shrike_lite {

// RP2040 pins wired to the onboard indicators and the ForgeFPGA.
inline constexpr std::uint32_t kMcuLedPin = 4;   // RP2040 user LED, active high
inline constexpr std::uint32_t kFpgaSckPin = 2;  // SPI0 SCK  -> FPGA pin 3
inline constexpr std::uint32_t kFpgaCsPin = 1;   // SPI0 CSn  -> FPGA pin 4
inline constexpr std::uint32_t kFpgaMosiPin = 3; // SPI0 TX   -> FPGA pin 5
inline constexpr std::uint32_t kFpgaMisoPin = 0; // SPI0 RX   <- FPGA pin 6
inline constexpr std::uint32_t kFpgaEnPin = 13;  // FPGA EN
inline constexpr std::uint32_t kFpgaPwrPin = 12; // FPGA PWR

// Default configuration clock. The FPGA supports up to 16 MHz; the vendor
// flashing code uses 1.6 MHz for reliable bring-up.
inline constexpr std::uint32_t kFpgaConfigSpiHz = 1'600'000;

// MCU user LED helpers.
void init_status_led();
void set_status_led(bool on);

// Reset/wake the FPGA and stream a complete MCU bitstream over SPI0.
// Returns false only for invalid arguments; success means the bytes were sent.
bool load_fpga(const std::uint8_t* bitstream,
               std::size_t size,
               std::uint32_t spi_hz = kFpgaConfigSpiHz);

}  // namespace shrike_lite
