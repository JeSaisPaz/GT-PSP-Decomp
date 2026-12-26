/* GT PSP EBOOT 0x00014210 - build a type-3 run-court event record and add it to the calendar. */
#include "r1_raceui.h"

void mcalendar_putruncour_callee(void *calendar, u32 event_id, u32 field_10, u32 a3,
                                 u8 field_14, u32 t1, u32 field_18, u32 t3,
                                 u8 field_05, u8 field_08, u8 field_0c, u32 field_1c)
{
    R1RaceEvent3 event;
    volatile u8 frame_spare[16];

    (void)a3;
    (void)t1;
    (void)t3;
    frame_spare[0] = 0;
    (void)frame_spare[0];
    event.event_id = event_id;
    event.flag = 3u;
    event.kind = field_05;
    event.field_08 = field_08;
    event.field_0c = field_0c;
    event.field_10 = field_10;
    event.field_14 = field_14;
    event.field_18 = field_18;
    event.field_1c = field_1c;
    r1_raceui_add_garage_event_00014168(calendar, &event);
}
