#define F_CPU 8000000UL
#include <avr/io.h>

int main(void)
{
	DDRB &= ~(1 << 7);  // PB7 as input (monitor pin)

	while (1)
	{
		if (PINB & (1 << 7))
		DDRB &= ~(1 << 4);  // PB7 = 1 -> make PB4 input (0)
		else
		DDRB |= (1 << 4);   // PB7 = 0 -> make PB4 output (1)
	}
}