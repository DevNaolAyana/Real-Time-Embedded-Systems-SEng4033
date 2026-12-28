#define F_CPU 8000000UL
#include <avr/io.h>

int main(void)
{
	DDRA &= ~(1 << 0);  // PA0 as input (switch)
	DDRB |= (1 << 2);   // PB2 as output (LED)

	while (1)
	{
		if (PINA & (1 << 0))
		PORTB |= (1 << 2);   // Switch HIGH -> LED ON
		else
		PORTB &= ~(1 << 2);  // Switch LOW  -> LED OFF
	}
}