/* GT PSP EBOOT 0x0005A8B8 - organizer_can_enter_course. */
#include "race.h"

u32 organizer_can_enter_course(OrganizerHandle *h)
{
    return (u8) (race_state_can_enter_course_000d3fb4(GT_LOAD_P(RaceState, GT_LOAD_P(OrganizerData, h->data)->race_state)) != 0);
}
