# BPI-CM9 GPIO

## Support level

BPI-CM9 (Amlogic A311Y3, A9 family) on the CM7 carrier is source-backed, build-tested and hardware-checked on a development image (see [Hardware validation](#hardware-validation-2026-12-05)). It remains `limited` until a named production image repeats that check. Detection matches the Device Tree model substrings `BPI-CM9`, `Banana Pi CM9`, `BananaPi CM9`, `bananapicm9` and `bananapi-cm9`; the CM7 carrier image reports `model = "BPI-CM9 + CM7"`.

The 40-pin header follows the Raspberry Pi layout. The carrier nets `HD-PIN03`..`HD-PIN40` were traced to two SoC GPIO banks: GPIOA (Linux `gpiochip576`, 20 lines) and GPIOD (Linux `gpiochip628`, 18 lines) on the vendor 6.12 kernel.

## Register backend

The A9 GPIO block is not laid out like the older Meson G12/SM1 blocks, so the Amlogic backend has a separate A9 path selected only for this board:

| Bank | GPIO registers | Pin-mux registers | Notes |
| --- | --- | --- | --- |
| GPIOA | `0xfe004280` (`0xfe004000` page) | `0xfe004040` | four bits per pad |
| GPIOD | `0xffa0405c` (`0xffa04000` page) | `0xffa04008` | GPIOD_16 mux is in `0xffa04010` bits 3:0, GPIOD_17 mux is in `0xffa04004` bits 23:20 |

Inside a bank the word offsets are input 0, output 1, direction 2 (1 = input), pull enable 3 and pull select 4 (1 = up). The addresses were checked against the kernel pinctrl regmap through debugfs on a running board. Mode readback follows the existing Meson convention: alternate function `n` is reported as `n + 1`.

The backend maps the GPIO pages through `/dev/mem`, so the kernel needs `CONFIG_DEVMEM=y`. `CONFIG_STRICT_DEVMEM=y` is fine (it only blocks RAM), but `CONFIG_IO_STRICT_DEVMEM=y` makes `mmap()` fail with `EPERM`, because the pinctrl driver has requested these register ranges. Use a kernel without `IO_STRICT_DEVMEM` (as Ubuntu and the BPI-CM9 v2.5 images do) or boot with `iomem=relaxed`. The vendor GKI kernel has no `/dev/mem` at all.

## 40-pin map

| Physical | Carrier signal | SoC pad | Linux GPIO | wiringPi | BCM-style | Default owner in the CM7 device tree |
| ---: | --- | --- | ---: | ---: | ---: | --- |
| 3 | I2C_I SDA | GPIOA_12 | 588 | 8 | 2 | free (controller not enabled) |
| 5 | I2C_I SCL | GPIOA_13 | 589 | 9 | 3 | free (controller not enabled) |
| 7 | GPIO | GPIOD_17 | 645 | 7 | 4 | free (open drain, see below) |
| 8 | UART_E TX | GPIOD_8 | 636 | 15 | 14 | free (controller not enabled) |
| 10 | UART_E RX | GPIOD_9 | 637 | 16 | 15 | free (controller not enabled) |
| 11 | GPIO | GPIOD_16 | 644 | 0 | 17 | free |
| 12 | GPIO | GPIOA_1 | 577 | 1 | 18 | free (TDM-B before v2.5) |
| 13 | GPIO | GPIOD_5 | 633 | 2 | 27 | IR receiver |
| 15 | GPIO | GPIOD_4 | 632 | 3 | 22 | free |
| 16 | GPIO | GPIOD_11 | 639 | 4 | 23 | PWM-G |
| 18 | GPIO | GPIOD_10 | 638 | 5 | 24 | free |
| 19 | SPI_C MOSI | GPIOA_8 | 584 | 12 | 10 | free (controller not enabled) |
| 21 | SPI_C MISO | GPIOA_9 | 585 | 13 | 9 | free (controller not enabled) |
| 22 | GPIO | GPIOA_17 | 593 | 6 | 25 | free |
| 23 | SPI_C CLK | GPIOA_10 | 586 | 14 | 11 | free (controller not enabled) |
| 24 | GPIO | GPIOA_16 | 592 | 10 | 8 | free |
| 26 | SPI_C SS0 | GPIOA_11 | 587 | 11 | 7 | free (controller not enabled) |
| 27 | GPIO | GPIOA_18 | 594 | 30 | 0 | free |
| 28 | GPIO | GPIOA_19 | 595 | 31 | 1 | free |
| 29 | GPIO | GPIOA_5 | 581 | 21 | 5 | free (TDM-B before v2.5) |
| 31 | GPIO | GPIOA_4 | 580 | 22 | 6 | free (TDM-B before v2.5) |
| 32 | GPIO | GPIOA_15 | 591 | 26 | 12 | free |
| 33 | GPIO | GPIOA_3 | 579 | 23 | 13 | free (TDM-B before v2.5) |
| 35 | GPIO | GPIOA_2 | 578 | 24 | 19 | free (TDM-B before v2.5) |
| 36 | GPIO | GPIOA_14 | 590 | 27 | 16 | free |
| 37 | GPIO | GPIOA_0 | 576 | 25 | 26 | free (TDM-B before v2.5) |
| 38 | GPIO | GPIOA_7 | 583 | 28 | 20 | free (TDM-B before v2.5) |
| 40 | GPIO | GPIOA_6 | 582 | 29 | 21 | free (TDM-B before v2.5) |

Power and ground pins (1, 2, 4, 6, 9, 14, 17, 20, 25, 30, 34, 39) are not GPIOs.

## Electrical notes

- Physical 7 (GPIOD_17) is an open-drain 3.3 V pad (`OD33Z` in the SoC ball list). Writing 1 releases the line (high impedance) instead of driving it high, and the internal pull-up/pull-down settings have no effect. Add an external pull-up to 3.3 V to use it as an output or as an input.
- Physical 3 and 5 (GPIOA_12/GPIOA_13) have 2.2 kΩ pull-ups to 3.3 V on the core board (R84/R82), so they read 1 even with the internal pull-down selected.
- Physical 27 and 28 (GPIOA_18/GPIOA_19) also read 1 with the internal pull-down selected, so an external pull-up is present (the usual HAT ID EEPROM bus position).

## Default device-tree owners

The CM7 device tree claims some header pads for other functions:

- GPIOA_0..GPIOA_7 (physical 37, 12, 35, 33, 31, 29, 40, 38) were muxed to the TDM-B audio interface in images before v2.5, although the CM7 carrier has no codec on it; the idle state also drove GPIOA_1..GPIOA_7 low. The v2.5 CM7 device tree drops the TDM-B pad mux, so these pads are free GPIOs.
- GPIOD_5 (physical 13) is the IR receiver input; GPIOD_11 (physical 16) is PWM-G.
- GPIOD_4 (physical 15) was the 32.768 kHz RTC clock input in images before v2.5. The CM7 carrier has no 32 kHz source, so v2.5 clocks the RTC from the 24 MHz crystal and releases the pad.
- I2C_I (physical 3/5), SPI_C (19/21/23/26) and UART_E (8/10) are not enabled, so no `/dev/i2c-*`, `/dev/spidev*` or `/dev/tty*` node exists for them. The library reports the board I2C/SPI device as unsupported instead of opening a generic node.

Selecting input or output on a claimed pad rewrites its mux register behind the owning kernel driver. Do it only on pads you know are unused, and expect the driver to stop working until the next boot.

IO voltage was not measured in this validation. Check the carrier documentation before connecting external circuits, and never apply 5 V to a header GPIO.

## Quick check

```python
import RPi.GPIO as GPIO

GPIO.setmode(GPIO.BOARD)
GPIO.setup(22, GPIO.OUT)       # physical 22, GPIOA_17 (push-pull)
GPIO.output(22, GPIO.HIGH)
print(GPIO.input(22))
GPIO.output(22, GPIO.LOW)
print(GPIO.input(22))
GPIO.setup(22, GPIO.IN, pull_up_down=GPIO.PUD_UP)
GPIO.cleanup()
```

## Hardware validation (2026-12-05)

Setup: BPI-CM9 v00 core board on the CM7 carrier, nothing connected to the 40-pin header. Development image Armbian 26.11.4 noble (BPI-CM9 v2.5 pre-release), vendor kernel `6.12.69-amlogic` with the distribution-complete configuration (`CONFIG_IO_STRICT_DEVMEM` unset, no `iomem=relaxed`), Device Tree model `BPI-CM9 + CM7` with the v2.5 TDM-B change. `gpiodetect` reports `GPIOA` (20 lines) and `GPIOD` (18 lines); `/dev/mem` is `crw-r----- root kmem`. Libraries: `wiringpi` 3.19 and `python3-rpi.gpio-bpi` 0.7.1+bpi1, built on the board from this source; RPi.GPIO reports `Banana Pi CM9[Amlogic A311Y3]`, 4096MB.

All 26 header pads that no kernel driver owns (physical 3, 5, 7, 8, 10, 11, 12, 15, 18, 19, 21, 22, 23, 24, 26, 27, 28, 29, 31, 32, 33, 35, 36, 37, 38 and 40) were checked:

| Check | Result |
| --- | --- |
| wiringPi: internal pull-up, then pull-down, read back | 1 / 0 on 21 pads; 1 / 1 on 3, 5, 27, 28 (external pull-ups); 0 / 0 on 7 (open drain) |
| The same pull settings read through the kernel (`gpioget`) | identical to wiringPi on every pad |
| wiringPi: output 1 / 0, read back | 1 / 0 on 25 pads; 0 / 0 on 7 (open drain, no pull-up) |
| Kernel drives 1 / 0 (`gpioset`), wiringPi reads | 1 / 0 on 25 pads; 0 / 0 on 7 |
| RPi.GPIO BOARD mode: pull-up/pull-down/output/`gpio_function` | 24 of 24 pads as expected (27/28 are rejected, see below) |
| RPi.GPIO BCM mode, including BCM 0/1 | 26 of 26 channels as expected |

As on a Raspberry Pi, RPi.GPIO rejects BOARD channels 27 and 28 (the ID EEPROM pins); use BCM 0 and 1 for them.

Not validated: edge interrupts, PWM, alternate functions, the header I2C/SPI/UART buses, the pads owned by IR/PWM-G, and IO voltage levels.
