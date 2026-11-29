# 4x4x4 LED Cube

A 64-LED cube built in 2014 around an ATmega328P (20 MHz), with bare-metal C drivers for the LED drivers and an SPI EEPROM, a switching power supply, and a PC-side pattern tool. Originally hosted on Google Code; recovered from the Google Code Archive in 2026.

> **Note:** This code is from the 2014 ATmega328P version of the cube. The final design was different: it ran on an MSP430 on the custom PCB in `pcb/gerbers/`, and it didn't use the EEPROM. Patterns were compiled into the firmware instead.

Videos: [prototype on an Arduino Uno](https://youtu.be/NEp89Av87Tg) · [LED driver test](https://youtu.be/1q4PZGS5so8)

## What's here

| Path | Contents |
| --- | --- |
| `uc/tlc5916/` | Driver for the TLC5916 LED drivers used in the final design |
| `uc/25aa1024/` | Read/write driver for the Microchip 25AA1024 1 Mbit SPI EEPROM |
| `uc/comm/` | SPI master and UART helpers for the ATmega328P |
| `pc/generator/` | Pattern generator that exports patterns as static C arrays (unfinished) |
| `pc/programmer/` | Serial programmer that sends patterns to the board over UART at 38400 baud |
| `pcb/gerbers/` | Gerber and drill files for the October 2015 PCB (KiCad 4.0, fabricated by OSH Park) |
| `docs/` | Design notes from the original project wiki |

The TLC5940 driver from the first design is in the Git history (removed in the last commit).

## Design notes

- [Architecture](docs/Architecture.md): microcontroller, LED driver and power supply choices
- [TLC5940](docs/TLC5940.md): lessons learned, including counting the grayscale clock with a hardware timer
- [RefreshRate](docs/RefreshRate.md): why the TLC5940 design refreshed at 1.2 kHz
- [25AA1024](docs/25AA1024.md): EEPROM driver, verified with oscilloscope captures
- [TL2575](docs/TL2575.md): switching 5 V supply, load and ripple testing

## Project history

| Date | Change |
| --- | --- |
| March 2014 | Replaced TLC5940 (12-bit PWM) with TLC5916 (on/off) drivers to resolve pattern memory limits; external EEPROM no longer needed |
| January 2014 | Added 25AA1024 EEPROM driver and UART pattern programmer |
| January 2014 | Raised system clock to 20 MHz and refresh to 1.2 kHz |
| January 2014 | Initial commit: TLC5940 driver and PC pattern tools |

## Status

This archive covers driver development. The final firmware (`main.c`), pattern data and KiCad source files were not committed and are lost. The Gerbers for the 2015 board survived and are in `pcb/gerbers/`; the videos show the finished build.

## What I'd do differently today

- Fix the TLC5916 init: `PORTC &= ~_BV(ED1) | ~_BV(ED2);` clears neither bit (should be `&= ~(_BV(ED1) | _BV(ED2))`), and SIN/SCLK direction bits are set on port C although those pins are on port B.
- Use interrupt-driven SPI instead of polling `SPIF` after every byte, which leaves idle gaps between bytes (visible in the scope captures). On a modern MCU, use DMA.
- Poll the EEPROM's status register for write completion instead of a fixed 10 ms delay.
- Replace blocking `_delay_ms()` frame timing with a timer interrupt.
- Note: the docs call the 25AA1024 "flash"; it is an SPI EEPROM, though its commands (WREN 0x06, WRITE 0x02, READ 0x03) match common SPI flash parts.
