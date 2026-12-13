/*
 * FILE: lcd.c
 * PURPOSE: Provides basic functions to control an HD44780-compatible LCD
 * in 4-bit mode using LPC214x GPIO pins.
 * CONNECTIONS: RS=P0.8, EN=P0.9, data lines D4-D7=P0.4-P0.7.
 */

#include <LPC214x.h>
#include "lcd.h"

#define LCD_RS   (1U << 8)  /* P0.8 */
#define LCD_EN   (1U << 9)  /* P0.9 */
#define LCD_DATA (0x0FU << 4) /* P0.4-P0.7 */

/* Approximate millisecond delay; exact duration depends on CPU clock. */
void delay_ms(unsigned int ms)
{
    volatile unsigned int i, j;
    for (i = 0; i < ms; i++)
        for (j = 0; j < 6000; j++);
}

/* Put four data bits on LCD pins and pulse Enable to latch them. */
static void lcd_write_nibble(unsigned char nibble)
{
    FIO0CLR = LCD_DATA;
    FIO0SET = ((unsigned int)(nibble & 0x0F) << 4);
    FIO0SET = LCD_EN; /* Enable pulse tells the LCD to accept this nibble. */
    delay_ms(1);
    FIO0CLR = LCD_EN;
}

/* Send an LCD instruction; RS=0 selects command mode. */
void lcd_cmd(unsigned char cmd)
{
    FIO0CLR = LCD_RS;
    lcd_write_nibble((unsigned char)(cmd >> 4));
    lcd_write_nibble((unsigned char)(cmd & 0x0F));
    delay_ms(2);
}

/* Send one character; RS=1 selects data mode. */
void lcd_data(unsigned char data)
{
    FIO0SET = LCD_RS;
    lcd_write_nibble((unsigned char)(data >> 4));
    lcd_write_nibble((unsigned char)(data & 0x0F));
    delay_ms(1);
}

/* Configure GPIO and initialize the LCD for 4-bit, two-line operation. */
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

/* Display characters until the null terminator is reached. */
void lcd_string(const char *str)
{
    while (*str)
        lcd_data((unsigned char)*str++);
}

/* Clear the LCD display and return the cursor to the home position. */
void lcd_clear(void)
{
    lcd_cmd(0x01);
    delay_ms(2);
}

/* Position the cursor; row is 1 or 2 and col is the character position. */
void lcd_goto(unsigned char row, unsigned char col)
{
    if (row == 1)
        lcd_cmd((unsigned char)(0x80 + col));
    else
        lcd_cmd((unsigned char)(0xC0 + col));
}
