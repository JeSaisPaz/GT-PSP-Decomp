/* GT PSP EBOOT 0x000143d4 - build a garage-event record with its message and add it to the calendar. */
#include "r1_raceui.h"

void mcalendar_putgaragee_callee(void *calendar, u32 event_id, u8 kind, u32 a3,
                                 u32 value_08, u32 t1, u8 byte_0c, u32 value_10,
                                 GT_PTR32(const char) *source_slot)
{
    /* The original leaves the padding and the bytes behind the message as they were on the stack, and the save
     * file contains them. Zero, so that equal games give equal saves. */
    R1RaceGarageEvent event = {0};

    (void)a3;
    (void)t1;
    event.event_id = event_id;
    event.flag = 1u;
    event.kind = kind;
    event.value_08 = value_08;
    event.byte_0c = byte_0c;
    event.value_10 = value_10;
    r1_raceui_strncpy_00378830(event.message, GT_LOAD_P(const char, *source_slot), 0x80u);
    r1_raceui_add_garage_event_00014168(calendar, &event);
}
