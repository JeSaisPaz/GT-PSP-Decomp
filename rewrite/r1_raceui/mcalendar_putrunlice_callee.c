/* GT PSP EBOOT 0x00014264 - build a type-2 run-list event record and add it to the calendar. */
#include "r1_raceui.h"

void mcalendar_putrunlice_callee(void *calendar, u32 event_id, u32 f05_word, u32 f06_word, u32 f07_word,
                                 u32 field_08)
{
    u8 f05 = (u8) f05_word;
    u8 f06 = (u8) f06_word;
    u8 f07 = (u8) f07_word;
    R1RaceEvent2 event;
    volatile u8 frame_spare[16];

    frame_spare[0] = 0;
    (void)frame_spare[0];
    event.event_id = event_id;
    event.flag = 2u;
    event.kind = f05;
    event.byte_06 = f06;
    event.byte_07 = f07;
    event.field_08 = field_08;
    r1_raceui_add_garage_event_00014168(calendar, &event);
}
