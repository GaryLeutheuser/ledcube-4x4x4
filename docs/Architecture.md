# Architecture

## Introduction
The LED Cube consists of the following key components:
- Microcontroller
- LED Drivers
- Power Supply

## Details
The parts selected for each of these components are outlined below, along with justification:

### Microcontroller
The microcontroller used is the [ATmega328p](http://www.atmel.com/devices/atmega328p.aspx). There are a number of features that this chip offers that are used for this project:

- SPI interface
- USART
- 16-bit and 8-bit Timer/Counters
- 20MHz operation
- Available in PDIP package
- 23 I/O lines

Perhaps the biggest factor is that this is a learning experience for me, and I was first exposed to the embedded world through the Arduino Uno, which featured this microcontroller. That being said, it still feels well-suited for the project. A reasonable amount of the hardware is utilized and the I/O is neither packed nor sparse.

Originally, the intention was to store patterns in memory on the microcontroller, but due to the nature of the LED drivers and the desired resolution, it became clear that 32K was not going to be nearly enough (though it is nice and roomy for the firmware).

### LED Drivers
Eight [TLC5916s](http://www.ti.com/product/tlc5916). These are serial (SPI), allowing for a smaller microcontroller to individually address all 64 LEDs. (Originally, the cube was multiplexed - each column of LEDs shared anodes and each plane shared cathodes. The move to use these LED drivers added a large increase in capability of the cube at the cost of a fair deal of complexity.)

On complexity, they're driven fairly simply: an 8-bit interface, with one bit representing the state of each LED. They can be chained together to address many LEDs with one serial bus.

### Power Supply
A TL2575 switching 5V regulator is used to regulate the 7 - 10V coming from an AC/DC transformer.

For programming the micro, the [AVRISP mkII](http://www.atmel.com/tools/avrispmkii.aspx) is used in conjunction with [AVRDUDE](https://savannah.nongnu.org/projects/avrdude).
