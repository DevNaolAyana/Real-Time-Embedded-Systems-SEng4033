#define F_CPU 8000000UL
#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include <stdint.h>

/* LCD Control Pins on PORTB (matches Lab 2 EN = PB5 convention) */
#define LCD_RS PB0
#define LCD_RW PB1
#define LCD_EN PB5

/* Button Pins on PORTC (active-low with internal pull-ups) */
#define BTN_START PC0
#define BTN_STOP  PC1
#define BTN_RESET PC2

volatile uint8_t tenths  = 0;
volatile uint8_t seconds = 0;
volatile uint8_t minutes = 0;
volatile uint8_t running = 0;

/* Timer1 Compare Match A ISR: triggers every 100 ms (0.1 s) */
ISR(TIMER1_COMPA_vect)
{
    if (running)
    {
        tenths++;
        if (tenths >= 10)
        {
            tenths = 0;
            seconds++;
            if (seconds >= 60)
            {
                seconds = 0;
                minutes++;
                if (minutes >= 100)
                {
                    minutes = 0;
                }
            }
        }
    }
}

void lcd_pulse_enable(void)
{
    PORTB |= (1 << LCD_EN);
    _delay_us(2);
    PORTB &= ~(1 << LCD_EN);
    _delay_us(50);
}

void lcd_cmd(uint8_t cmd)
{
    PORTB &= ~(1 << LCD_RS);  // RS = 0 for command
    PORTB &= ~(1 << LCD_RW);  // RW = 0 for write
    PORTD = cmd;
    lcd_pulse_enable();
    if (cmd == 0x01 || cmd == 0x02)
        _delay_ms(2);
}

void lcd_data(char data)
{
    PORTB |= (1 << LCD_RS);   // RS = 1 for data
    PORTB &= ~(1 << LCD_RW);  // RW = 0 for write
    PORTD = (uint8_t)data;
    lcd_pulse_enable();
}

void lcd_print(const char *str)
{
    while (*str)
    {
        lcd_data(*str++);
    }
}

void lcd_set_cursor(uint8_t row, uint8_t col)
{
    uint8_t addr = (row == 0) ? (0x80 + col) : (0xC0 + col);
    lcd_cmd(addr);
}

void lcd_init(void)
{
    DDRD = 0xFF;  // PORTD (D0-D7) as output
    DDRB |= (1 << LCD_RS) | (1 << LCD_RW) | (1 << LCD_EN);

    _delay_ms(20);
    lcd_cmd(0x38);  // 8-bit mode, 2 lines, 5x7 font
    lcd_cmd(0x0C);  // Display ON, cursor OFF
    lcd_cmd(0x06);  // Auto-increment cursor right
    lcd_cmd(0x01);  // Clear display
}

void timer1_init(void)
{
    /* CTC Mode (WGM12 = 1), Prescaler = 64 (CS11 = 1, CS10 = 1)
       Timer tick = 8 MHz / 64 = 125 kHz (8 us)
       100 ms = 12,500 ticks -> OCR1A = 12499 */
    TCCR1A = 0x00;
    TCCR1B = (1 << WGM12) | (1 << CS11) | (1 << CS10);
    OCR1A  = 12499;
    TIMSK |= (1 << OCIE1A);
}

void buttons_init(void)
{
    DDRC &= ~((1 << BTN_START) | (1 << BTN_STOP) | (1 << BTN_RESET));
    PORTC |= (1 << BTN_START) | (1 << BTN_STOP) | (1 << BTN_RESET);
}

void update_display(uint8_t m, uint8_t s, uint8_t t, uint8_t state)
{
    lcd_set_cursor(0, 11);
    if (state)
        lcd_print("RUN ");
    else if (m == 0 && s == 0 && t == 0)
        lcd_print("RDY ");
    else
        lcd_print("STOP");

    /* Convert digits to ASCII by adding '0' (0x30) */
    lcd_set_cursor(1, 6);
    lcd_data('0' + (m / 10));
    lcd_data('0' + (m % 10));
    lcd_data(':');
    lcd_data('0' + (s / 10));
    lcd_data('0' + (s % 10));
    lcd_data('.');
    lcd_data('0' + t);
}

int main(void)
{
    lcd_init();
    buttons_init();
    timer1_init();

    lcd_set_cursor(0, 0);
    lcd_print("STOPWATCH [RDY ]");
    lcd_set_cursor(1, 0);
    lcd_print("TIME: 00:00.0");

    sei();  // Enable global interrupts

    while (1)
    {
        /* Start button (active-low on PC0) */
        if (!(PINC & (1 << BTN_START)))
        {
            _delay_ms(20);
            if (!(PINC & (1 << BTN_START)))
            {
                running = 1;
            }
        }

        /* Stop button (active-low on PC1) */
        if (!(PINC & (1 << BTN_STOP)))
        {
            _delay_ms(20);
            if (!(PINC & (1 << BTN_STOP)))
            {
                running = 0;
            }
        }

        /* Reset button (active-low on PC2) */
        if (!(PINC & (1 << BTN_RESET)))
        {
            _delay_ms(20);
            if (!(PINC & (1 << BTN_RESET)))
            {
                cli();
                running = 0;
                tenths  = 0;
                seconds = 0;
                minutes = 0;
                sei();
            }
        }

        /* Atomic snapshot of time variables */
        cli();
        uint8_t m = minutes;
        uint8_t s = seconds;
        uint8_t t = tenths;
        uint8_t st = running;
        sei();

        update_display(m, s, t, st);
        _delay_ms(20);
    }
}