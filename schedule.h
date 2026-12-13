/*
 * FILE: schedule.h
 * PURPOSE: Defines the SCHEDULE structure and declares schedule functions.
 * The structure stores device ON and OFF hours and minutes.
 */

#ifndef SCHEDULE_H
#define SCHEDULE_H

typedef struct
{
    unsigned int on_hour;
    unsigned int on_min;
    unsigned int off_hour;
    unsigned int off_min;
} SCHEDULE;

unsigned int schedule_is_active(unsigned int hour,
                                unsigned int minute,
                                const SCHEDULE *s);

unsigned int schedule_is_valid(const SCHEDULE *s);

#endif
