/*
	TLC 5940 Driver for the ATmega328p.
	Pin assignments:

	TLC	ATmega328p
	------------------
	DCPRG	PC0
	VPRG	PC1
	XLAT	PC2
	BLANK	PC3
	GSCLK	PD5/PD6 (The two must be shorted.)
	SIN	PB3
	SCLK	PB5
	XERR	NC

	This driver utilizes the following hardware capabilities of the
	ATmega328p:
		SPI
		16-bit timer/counter
		8-bit timer/counter
*/

#ifndef _TLC5940_H_
#define _TLC5940_H_

#include <inttypes.h>
#include <stdio.h>

#include <avr/io.h>
#include <avr/cpufunc.h>
#include <avr/interrupt.h>
#include <util/atomic.h>

#define F_CPU 20000000

//SPI functions
void spi_init(void);
void spi_off(void);
void spi_transmit(uint8_t data);

void gs_counter_init(void);
void pwm_fast(void);
void gsclk(void);

void led_driver_init(void);
//It is the calling programs responsibility to feed index
void gs_cycle(uint8_t *ptr);
void LED_write(uint8_t led, int brightness);

#endif
