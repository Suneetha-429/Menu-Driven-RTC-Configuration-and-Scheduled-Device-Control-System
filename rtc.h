/*
 * FILE: rtc.h
 * PURPOSE: Defines the RTC_TIME structure and declares RTC functions.
 * RTC_TIME stores time, weekday, date, month, and year values.
 */

#ifndef RTC_H
#define RTC_H

typedef struct
{
    unsigned int sec;
    unsigned int min;
    unsigned int hour;
    unsigned int dow;   /* 0-6; convention chosen by application */
    unsigned int date;
    unsigned int month;
    unsigned int year;
} RTC_TIME;

void rtc_init(void);
void rtc_read(RTC_TIME *t);
void rtc_set(const RTC_TIME *t);
unsigned int valid_date(const RTC_TIME *t);

#endif
