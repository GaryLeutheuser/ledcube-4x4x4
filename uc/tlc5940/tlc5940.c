#include "tlc5940.h"

uint8_t FirstCycleFlag;
volatile int CycleDone = 1;

//When the 16bit timer counts 4096
ISR(TIMER1_COMPA_vect)
{
	//Shut off PWM
	TCCR0A = 0;
	TCCR0B = 0;
	//Reset counter
	ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
		TCNT1 = 0;
	}
	//Blank high
	PORTC |= _BV(PC3);
	//Pulse XLAT
	PORTC |= _BV(PC2);
	PORTC &= ~_BV(PC2);
	//Extra SCLK pulse for first cycle only
	if (FirstCycleFlag == 1) {
		PORTB |= _BV(PB5);
		PORTB &= ~_BV(PB5);
	}
	FirstCycleFlag = 0;
	CycleDone = 1;
}

void led_driver_init(void)
{
	//Set outputs
	DDRC |= _BV(PC0) | _BV(PC1) | _BV(PC2) | _BV(PC3);
	//Initial stuff (get through dot correction data, etc...yellow block)
	PORTC |= _BV(PC1) | _BV(PC3);
}

//Feed data and GS clock 
void gs_cycle(uint8_t *ptr)
{
	while (CycleDone == 0)
		;
	if(_BV(PC1) ==  (_BV(PC1) & PORTC)) {
		PORTC &= ~_BV(PC1);
		FirstCycleFlag = 1;
	}

	//Blank low
	PORTC &= ~_BV(PC3);
	//Start grayscale PWM, rest of sequence is in interrupt
	gsclk();
	//Send serial data (384 bits / 48 bytes)
	spi_init();
	
	for(uint8_t i = 0; i < 48; ++i) {
		spi_transmit(*(ptr+i));
	}

	spi_off();
}

//******SPI******
void spi_init(void)
{
	//MOSI MISO SCK are output
	DDRB |= _BV(PB2) | _BV(PB3) | _BV(PB5);
	//Enable Master SPI
	SPCR = _BV(SPE) | _BV(MSTR);
	//Double SPI with no prescale = 1/2 Fosc
	SPSR = _BV(SPI2X);
}

void spi_off(void)
{
	SPCR = 0;
}

void spi_transmit(uint8_t data)
{
	SPDR = data;
	loop_until_bit_is_set(SPSR, SPIF);
}

//******GRAYSCALE******
void pwm_fast(void)
{		
	CycleDone = 0;
	//Enable output driver
	DDRD |= _BV(PD6);
	//Fast PWM, TOP = OCRA, toggle OC0A on compare match
	TCCR0A = _BV(WGM00) | _BV(WGM01) | _BV(COM0A0);
	TCCR0B = _BV(WGM02) | _BV(CS00);
	//50% duty cycle @ 10MHz = 1.2kHz Grayscale Cycles See wiki page on
	//refresh rate for justification of such a high refresh rate.
	OCR0A = 2;
}

//NOTE: PD6 must be shorted to PD5 (GS PWM to T1)
void gs_counter_init(void)
{
	//External clock, clock on rising edge (GS PWM)
	TCCR1B = _BV(CS12) | _BV(CS11) | _BV(CS10);
	//Set output compare to 4096
	ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
		OCR1A = 4095; //I believe index starts at 0, hence 4095
	}
	//Enable output compare A interrupt
	TIMSK1 = _BV(OCIE1A);
}

void gsclk(void)
{
	sei();
	gs_counter_init();
	pwm_fast();
}
