/*
 * FILE: lcd.h
 * PURPOSE: Public function declarations for LCD initialization,
 * command/data writing, text display, clearing, and cursor positioning.
 */

#ifndef LCD_H
#define LCD_H

void delay_ms(unsigned int ms);
void lcd_init(void);
void lcd_cmd(unsigned char cmd);
void lcd_data(unsigned char data);
void lcd_string(const char *str);
void lcd_clear(void);
void lcd_goto(unsigned char row, unsigned char col);

#endif
