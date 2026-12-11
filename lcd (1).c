#include <LPC214x.h>
#include "lcd.h"

#define LCD_RS   (1U << 8)  /* P0.8 */
#define LCD_EN   (1U << 9)  /* P0.9 */
#define LCD_DATA (0x0FU << 4) /* P0.4-P0.7 */

void delay_ms(unsigned int ms)
{
    volatile unsigned int i, j;
    for (i = 0; i < ms; i++)
        for (j = 0; j < 6000; j++);
}

static void lcd_write_nibble(unsigned char nibble)
{
    FIO0CLR = LCD_DATA;
    FIO0SET = ((unsigned int)(nibble & 0x0F) << 4);
    FIO0SET = LCD_EN;
    delay_ms(1);
    FIO0CLR = LCD_EN;
}

void lcd_cmd(unsigned char cmd)
{
    FIO0CLR = LCD_RS;
    lcd_write_nibble((unsigned char)(cmd >> 4));
    lcd_write_nibble((unsigned char)(cmd & 0x0F));
    delay_ms(2);
}

void lcd_data(unsigned char data)
{
    FIO0SET = LCD_RS;
    lcd_write_nibble((unsigned char)(data >> 4));
    lcd_write_nibble((unsigned char)(data & 0x0F));
    delay_ms(1);
}

void lcd_init(void)
{
    FIO0DIR |= LCD_RS | LCD_EN | LCD_DATA;
    FIO0CLR = LCD_RS | LCD_EN | LCD_DATA;
    delay_ms(20);

    /* Standard HD44780 4-bit initialization sequence */
    FIO0CLR = LCD_RS;
    lcd_write_nibble(0x03);
    delay_ms(5);
    lcd_write_nibble(0x03);
    delay_ms(1);
    lcd_write_nibble(0x03);
    delay_ms(1);
    lcd_write_nibble(0x02);

    lcd_cmd(0x28); /* 4-bit, 2-line, 5x8 */
    lcd_cmd(0x0C); /* Display ON, cursor OFF */
    lcd_cmd(0x06); /* Entry mode */
    lcd_cmd(0x01); /* Clear */
    delay_ms(2);
}

void lcd_string(const char *str)
{
    while (*str)
        lcd_data((unsigned char)*str++);
}

void lcd_clear(void)
{
    lcd_cmd(0x01);
    delay_ms(2);
}

void lcd_goto(unsigned char row, unsigned char col)
{
    if (row == 1)
        lcd_cmd((unsigned char)(0x80 + col));
    else
        lcd_cmd((unsigned char)(0xC0 + col));
}
