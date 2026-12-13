/*
 * FILE: rtc.c
 * PURPOSE: Initializes and accesses the LPC214x Real-Time Clock (RTC).
 * Also validates entered time and calendar date values.
 *
 * CLOCK NOTE: PCLK_HZ must match the peripheral clock configured by the
 * startup code. The prescaler values below assume a 15 MHz PCLK and
 * a 32.768 kHz RTC clock source.
 */

#include <LPC214x.h>
#include "rtc.h"

/*
 * Adjust PCLK_HZ to match the peripheral clock configured in startup code.
 * This example assumes PCLK = 15 MHz and a 32.768 kHz RTC crystal.
 */
#define PCLK_HZ 15000000UL

/* Return non-zero for leap years using Gregorian calendar rules. */
static unsigned int is_leap_year(unsigned int year)
{
    /* A leap year is divisible by 400, or by 4 but not by 100. */
    return ((year % 400U == 0U) ||
            ((year % 4U == 0U) && (year % 100U != 0U)));
}

/* Power up the RTC, calculate prescaler values, and enable counting. */
void rtc_init(void)
{
    PCONP |= (1U << 9); /* Power to RTC */

    CCR = 0;
    PREINT = (PCLK_HZ / 32768UL) - 1UL;
    PREFR = PCLK_HZ - ((PREINT + 1UL) * 32768UL);
    CCR = 1; /* Enable RTC */
}

/* Read a consistent RTC snapshot by checking seconds before and after. */
void rtc_read(RTC_TIME *t)
{
    unsigned int sec_before, sec_after;

    do
    {
        sec_before = SEC;
        t->min = MIN;
        t->hour = HOUR;
        t->dow = DOW;
        t->date = DOM;
        t->month = MONTH;
        t->year = YEAR;
        sec_after = SEC;
    } while (sec_before != sec_after);

    t->sec = sec_after;
}

/* Stop the RTC, write all supplied fields, then restart the RTC. */
void rtc_set(const RTC_TIME *t)
{
    CCR = 0;

    SEC = t->sec;
    MIN = t->min;
    HOUR = t->hour;
    DOW = t->dow;
    DOM = t->date;
    MONTH = t->month;
    YEAR = t->year;

    CCR = 1;
}

/* Check time limits and the correct number of days in the given month. */
unsigned int valid_date(const RTC_TIME *t)
{
    unsigned int max_days;

    if (t->year < 2000U || t->year > 2099U) return 0;
    if (t->month < 1U || t->month > 12U) return 0;
    if (t->hour > 23U || t->min > 59U || t->sec > 59U) return 0;
    if (t->dow > 6U) return 0;

    if (t->month == 4U || t->month == 6U ||
        t->month == 9U || t->month == 11U)
        max_days = 30U;
    else if (t->month == 2U)
        max_days = is_leap_year(t->year) ? 29U : 28U;
    else
        max_days = 31U;

    return (t->date >= 1U && t->date <= max_days);
}
