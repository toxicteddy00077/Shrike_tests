// Board definition for the Vicharak Shrike-lite (RP2040 + SLG47910 ForgeFPGA).
//
// Used through PICO_BOARD=shrike_lite and PICO_BOARD_HEADER_DIRS=firmware/boards.
// This header is also included by assembly, so keep it to preprocessor directives.

#ifndef _BOARDS_SHRIKE_LITE_H
#define _BOARDS_SHRIKE_LITE_H

pico_board_cmake_set(PICO_PLATFORM, rp2040)

#define VICHARAK_SHRIKE_LITE

// Onboard user LED, driven by the RP2040. Active high.
#ifndef PICO_DEFAULT_LED_PIN
#define PICO_DEFAULT_LED_PIN 4
#endif

// SPI0 is wired to the FPGA configuration/link pins.
#ifndef PICO_DEFAULT_SPI
#define PICO_DEFAULT_SPI 0
#endif
#ifndef PICO_DEFAULT_SPI_RX_PIN
#define PICO_DEFAULT_SPI_RX_PIN 0   // FPGA SPI_SO / CONFIG
#endif
#ifndef PICO_DEFAULT_SPI_CSN_PIN
#define PICO_DEFAULT_SPI_CSN_PIN 1  // FPGA SPI_SS
#endif
#ifndef PICO_DEFAULT_SPI_SCK_PIN
#define PICO_DEFAULT_SPI_SCK_PIN 2  // FPGA SPI_SCLK
#endif
#ifndef PICO_DEFAULT_SPI_TX_PIN
#define PICO_DEFAULT_SPI_TX_PIN 3   // FPGA SPI_SI / MOSI
#endif

// QSPI flash: W25Q32JV, 4 MB (32 Mbit).
#define PICO_BOOT_STAGE2_CHOOSE_W25Q080 1

#ifndef PICO_FLASH_SPI_CLKDIV
#define PICO_FLASH_SPI_CLKDIV 2
#endif

pico_board_cmake_set_default(PICO_FLASH_SIZE_BYTES, (4 * 1024 * 1024))
#ifndef PICO_FLASH_SIZE_BYTES
#define PICO_FLASH_SIZE_BYTES (4 * 1024 * 1024)
#endif

#ifndef PICO_RP2040_B0_SUPPORTED
#define PICO_RP2040_B0_SUPPORTED 1
#endif

#endif  // _BOARDS_SHRIKE_LITE_H
