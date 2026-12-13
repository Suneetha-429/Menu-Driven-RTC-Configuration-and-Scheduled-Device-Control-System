/*
 * FILE: schedule.c
 * PURPOSE: Checks whether a device schedule is valid and determines
 * whether the current time falls inside the scheduled ON interval.
 * Schedules that cross midnight are supported (for example, 22:00-06:00).
 */

#include "schedule.h"

/* Reject out-of-range times and identical ON/OFF times. */
unsigned int schedule_is_valid(const SCHEDULE *s)
{
    if (s->on_hour > 23U || s->off_hour > 23U) return 0;
    if (s->on_min > 59U || s->off_min > 59U) return 0;

    if (s->on_hour == s->off_hour &&
        s->on_min == s->off_min)
        return 0;

    return 1;
}

/* Return non-zero when the current time is within the scheduled ON period. */
unsigned int schedule_is_active(unsigned int hour,
                                unsigned int minute,
                                const SCHEDULE *s)
{
    unsigned int now, on, off;

    /* Convert each time to minutes after midnight for easy comparison. */
    now = hour * 60U + minute;
    on = s->on_hour * 60U + s->on_min;
    off = s->off_hour * 60U + s->off_min;

    if (on < off)
        return (now >= on && now < off);

    /* Overnight schedule, e.g. 22:00 to 06:00 */
    return (now >= on || now < off);
}
