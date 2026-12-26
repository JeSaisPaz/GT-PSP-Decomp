/*
 * Shared Calendar class types (guest 32-bit layout, 0x13a0c-0x16208).
 * Owner: Race3 (race setup and rules). All rewrites touching MCalendar / CalendarData
 * include this header.
 */
#ifndef GT_TYPES_CALENDAR_H
#define GT_TYPES_CALENDAR_H

#include "../gt_types.h"

#define CALENDAR_EVENT_COUNT 100
#define CALENDAR_EVENT_SIZE  0x94

typedef struct CalendarEvent {
    u32 day;                           /* +0x00 */
    u8 kind;                           /* +0x04: 0 none, 1 garage, 2 license, 3 course */
    u8 subtype;                        /* +0x05 */
    u8 field_06;                       /* +0x06 */
    u8 field_07;                       /* +0x07 */
    u32 value_08;                      /* +0x08 */
    u8 field_0c;                       /* +0x0C */
    u8 pad_0d[3];                      /* +0x0D */
    u32 value_10;                      /* +0x10 */
    union {
        char text[0x80];               /* +0x14: garage-event text */
        struct {
            u8 flags;                  /* +0x14: course-event flags */
            u8 pad_15[3];
            u32 pair1_low;             /* +0x18 */
            u32 lap_limit;             /* +0x1C */
        } course;
    } payload;
} CalendarEvent;

typedef struct CalendarData {
    u32 today;                         /* +0x00: current day number */
    u32 unk_04;                        /* +0x04 */
    u32 write_index;                   /* +0x08 */
    u32 read_index;                    /* +0x0C */
    s32 count;                         /* +0x10 */
    CalendarEvent events[CALENDAR_EVENT_COUNT]; /* +0x14: ring of 100 */
} CalendarData;

/* Name tables used by the calendar event builders: key -> text. */
typedef struct CalendarTextEntry {
    u32 key;                           /* +0x00 */
    GT_PTR32(const char) text;                  /* +0x04 */
} CalendarTextEntry;

typedef struct CalendarTextTable {
    GT_PTR32(const CalendarTextEntry) entries;  /* +0x00 */
    u32 count;                         /* +0x04 */
} CalendarTextTable;

typedef struct MCalendar {
    u32 base_00[5];                    /* +0x00: GtAdhocObject script object base */
    GT_PTR32(CalendarData) data;                /* +0x14 */
} MCalendar;

_Static_assert(sizeof(CalendarEvent) == CALENDAR_EVENT_SIZE, "CalendarEvent size");
_Static_assert(offsetof(CalendarEvent, payload) == 0x14, "CalendarEvent payload");
_Static_assert(sizeof(CalendarData) == 0x14 + CALENDAR_EVENT_COUNT * CALENDAR_EVENT_SIZE,
               "CalendarData size");
_Static_assert(offsetof(CalendarData, events) == 0x14, "CalendarData events");

#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(MCalendar) == 0x18, "MCalendar script object size");
_Static_assert(offsetof(MCalendar, data) == 0x14, "MCalendar data");
#endif

#endif /* GT_TYPES_CALENDAR_H */
