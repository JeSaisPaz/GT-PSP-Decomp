/* GT PSP EBOOT 0x0001399c - split the calendar date word into day, month and year. */
#include "r1_raceui.h"

extern u32 fn_00317420(u32 value);

u32 mcalendar_today_callee(u32 *source, u32 *out_day, u32 *out_month, u32 *out_year)
{
    u32 value = fn_00317420(*source);
    s32 day = (s32)(s16)(value & 0xffffu);

    *out_day = (u32)day;
    *out_month = (value >> 16) & 0xffu;
    *out_year = value >> 24;
    return (u32)day;
}
