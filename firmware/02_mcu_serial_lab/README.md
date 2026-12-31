# Lesson 1 — MCU C++: USB serial LED controller

This lesson introduces the RP2040 side of the board:

- GPIO output
- non-blocking timing with a timestamp
- reading USB serial input
- a small C++ state machine (`enum class` + `struct`)
- rebooting back into the bootloader from firmware

The FPGA still runs the reference LED-blink bitstream, so the FPGA LED keeps
blinking. Your commands control the **MCU LED** only.

## Run it

From the repository root:

```bash
source tools/env.sh
tools/build_firmware.sh firmware/02_mcu_serial_lab
```

Flash `firmware/02_mcu_serial_lab/build/shrike_mcu_serial_lab.uf2` with
`tools/flash_uf2.sh` while the board is in `RPI-RP2` mode.

Open the serial monitor (make sure `/dev/ttyACM0` is readable):

```bash
python3 tools/serial_monitor.py /dev/ttyACM0
```

Press `h` or `?` to print the command list again.

| Key | Action |
|---|---|
| `0` | MCU LED off |
| `1` | MCU LED on |
| `s` | slow blink, 500 ms between toggles |
| `f` | fast blink, 100 ms between toggles |
| `h` or `?` | help |
| `b` | reboot into the USB bootloader (`RPI-RP2`) |
| `Ctrl-C` | leave the serial monitor |

## What to observe

- After boot, the **MCU LED** blinks slowly and the **FPGA LED** blinks about
  once per second.
- Pressing `0` or `1` changes the MCU LED immediately, while the FPGA LED keeps
  blinking.
- Pressing `s` and `f` changes the MCU blink speed.
- Pressing an unknown key prints an error without stopping the program.

## How it works

### 1. Non-blocking blink

`00_blink_mcu` used:

```cpp
while (true) {
    toggle_led();
    sleep_ms(500);
}
```

That is easy, but while the CPU sleeps for 500 ms it cannot process serial
input. `02_mcu_serial_lab` instead remembers the last toggle time and checks it
on every pass through a fast loop:

```cpp
if (now_ms - last_toggle_ms >= blink_period_ms) {
    last_toggle_ms = now_ms;
    toggle_led();
}
```

`sleep_ms(1)` keeps the loop from spinning at full speed. The "fast" blink uses
a 100 ms period, so a 1 ms loop delay is small enough not to matter.

### 2. `LedController`

`LedController` groups the LED state and behavior:

- `mode`: off, on, or blink (`enum class LedMode`)
- `blink_period_ms`: how long between toggles in blink mode
- `on`: current LED state
- `last_toggle_ms`: timestamp of the last toggle

`set_mode()` applies a new command immediately and resets the blink timing.
`update()` is called continuously from `main()` and moves the LED to the
requested state.

Using `enum class` instead of raw numbers means the compiler can catch typos
like `LedMode::of` at compile time.

### 3. Reading serial input

```cpp
const int c = getchar_timeout_us(0);
if (c != PICO_ERROR_TIMEOUT) {
    handle_command(c, led, now_ms);
}
```

`getchar_timeout_us(0)` does not wait: it returns either one received byte or
`PICO_ERROR_TIMEOUT` when nothing is waiting. That is what keeps the LED timing
and serial handling independent.

### 4. Rebooting to the bootloader

```cpp
reset_usb_boot(0, 0);
```

This jumps back into the RP2040 ROM bootloader and shows up as `RPI-RP2`. The
firmware itself is still in flash; it is not erased. Unplugging and replugging
normally will boot the firmware again.

## Exercises

1. Change the slow and fast periods to other values. Which values are still
   visible to the human eye?
2. Add a command that toggles between the current mode and off.
3. Add `+` and `-` commands that increase/decrease the blink period by 100 ms,
   with a minimum and maximum limit.
4. Challenge: add a `3` command that blinks the LED exactly three times and
   then turns it off, without blocking serial input. (Hint: add a `blinks_left`
   field to `LedController`.)

## Next

The next MCU-side step is hardware timers and PWM. In parallel, once Renesas
Go Configure is installed, we will build our own Verilog LED design and replace
the reference bitstream.
