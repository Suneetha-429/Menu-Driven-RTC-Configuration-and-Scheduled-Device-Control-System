#include <LPC214x.h>
#include <stdio.h>
#include "lcd.h"
#include "keypad.h"
#include "rtc.h"
#include "schedule.h"

#define LED_PIN (1U << 24) /* P1.24 */
#define EINT0_IRQ 14U

volatile unsigned int menu_request = 0;
static unsigned int rtc_configured = 0;
static unsigned int schedule_configured = 0;

static RTC_TIME current_time;
static SCHEDULE device_schedule;

void EINT0_ISR(void) __irq
{
    menu_request = 1;
    EXTINT = 1U;       /* Clear EINT0 interrupt flag */
    VICVectAddr = 0U;  /* End of interrupt */
}

static void eint0_init(void)
{
    PINSEL0 &= ~(3U << 2);
    PINSEL0 |=  (1U << 2); /* P0.1 = EINT0 */

    EXTMODE |= 1U;         /* Edge-sensitive */
    EXTPOLAR &= ~1U;       /* Falling edge */
    EXTINT = 1U;

    VICIntSelect &= ~(1U << EINT0_IRQ);
    VICVectAddr0 = (unsigned int)EINT0_ISR;
    VICVectCntl0 = (1U << 5) | EINT0_IRQ;
    VICIntEnable = (1U << EINT0_IRQ);
}

static unsigned int read_number(unsigned int max_digits)
{
    char key;
    char buffer[5];
    unsigned int count = 0, i, value = 0;

    while (1)
    {
        key = keypad_getkey();
        if (key == 0) continue;

        if (key >= '0' && key <= '9')
        {
            if (count < max_digits)
            {
                buffer[count] = key;
                count++;
                lcd_data((unsigned char)key);
            }
        }
        else if (key == '*')
        {
            if (count > 0)
            {
                count--;
                lcd_cmd(0x10); /* Move cursor left */
                lcd_data(' ');
                lcd_cmd(0x10);
            }
        }
        else if (key == '#')
        {
            break;
        }
    }

    for (i = 0; i < count; i++)
        value = (value * 10U) + (unsigned int)(buffer[i] - '0');

    return value;
}

static unsigned int input_field(const char *message,
                                unsigned int digits)
{
    unsigned int value;

    lcd_clear();
    lcd_goto(1, 0);
    lcd_string(message);
    lcd_goto(2, 0);
    value = read_number(digits);

    return value;
}

static void show_message(const char *line1, const char *line2)
{
    lcd_clear();
    lcd_goto(1, 0);
    lcd_string(line1);
    lcd_goto(2, 0);
    lcd_string(line2);
    delay_ms(1200);
}

static void edit_rtc(void)
{
    RTC_TIME temp;

    temp.hour  = input_field("Hour 00-23:", 2);
    temp.min   = input_field("Minute 00-59:", 2);
    temp.sec   = input_field("Second 00-59:", 2);
    temp.dow   = input_field("Weekday 0-6:", 1);
    temp.date  = input_field("Date:", 2);
    temp.month = input_field("Month:", 2);
    temp.year  = input_field("Year 2000-2099:", 4);

    if (valid_date(&temp))
    {
        rtc_set(&temp);
        rtc_configured = 1;
        show_message("RTC UPDATED", "SUCCESS");
    }
    else
    {
        show_message("INVALID RTC", "TRY AGAIN");
    }
}

static void edit_schedule(void)
{
    SCHEDULE temp;

    temp.on_hour  = input_field("ON hour 00-23:", 2);
    temp.on_min   = input_field("ON minute:", 2);
    temp.off_hour = input_field("OFF hour 00-23:", 2);
    temp.off_min  = input_field("OFF minute:", 2);

    if (schedule_is_valid(&temp))
    {
        device_schedule = temp;
        schedule_configured = 1;
        show_message("SCHEDULE SAVED", "SUCCESS");
    }
    else
    {
        show_message("INVALID SCHEDULE", "TRY AGAIN");
    }
}

static void menu(void)
{
    char key = 0;

    while (key != '3')
    {
        lcd_clear();
        lcd_goto(1, 0);
        lcd_string("1:EDIT RTC");
        lcd_goto(2, 0);
        lcd_string("2:SCHED 3:EXIT");

        key = 0;
        while (key == 0)
            key = keypad_getkey();

        if (key == '1')
            edit_rtc();
        else if (key == '2')
            edit_schedule();
    }

    show_message("MENU CLOSED", "");
}

static void display_clock(const RTC_TIME *t)
{
    char line[17];

    lcd_clear();
    sprintf(line, "%02u:%02u:%02u",
            t->hour, t->min, t->sec);
    lcd_goto(1, 0);
    lcd_string(line);

    sprintf(line, "%02u/%02u/%04u",
            t->date, t->month, t->year);
    lcd_goto(2, 0);
    lcd_string(line);
}

static void display_status(unsigned int device_on)
{
    char line[17];

    lcd_clear();
    lcd_goto(1, 0);
    lcd_string(device_on ? "DEVICE: ON" : "DEVICE: OFF");

    sprintf(line, "ON%02u:%02u OFF%02u:%02u",
            device_schedule.on_hour,
            device_schedule.on_min,
            device_schedule.off_hour,
            device_schedule.off_min);
    lcd_goto(2, 0);
    lcd_string(line);
}

int main(void)
{
    unsigned int device_on;
    unsigned int display_count = 0;

    FIO1DIR |= LED_PIN;
    FIO1CLR = LED_PIN;

    lcd_init();
    keypad_init();
    rtc_init();
    eint0_init();

    show_message("RTC CONTROL", "SYSTEM START");

    while (1)
    {
        if (menu_request)
        {
            menu_request = 0;
            delay_ms(30); /* Basic switch debounce */
            menu();
            display_count = 0;
        }

        rtc_read(&current_time);

        if (rtc_configured && schedule_configured)
        {
            device_on = schedule_is_active(current_time.hour,
                                           current_time.min,
                                           &device_schedule);
        }
        else
        {
            device_on = 0;
        }

        if (device_on)
            FIO1SET = LED_PIN;
        else
            FIO1CLR = LED_PIN;

        /* Alternate clock and status screens */
        if (display_count == 0)
        {
            if (rtc_configured)
                display_clock(&current_time);
            else
                show_message("SET RTC FIRST", "");
        }
        else if (display_count == 10)
        {
            if (schedule_configured)
                display_status(device_on);
            else
                show_message("SET SCHEDULE", "");
        }

        display_count++;
        if (display_count >= 20)
            display_count = 0;

        delay_ms(100);
    }
}
