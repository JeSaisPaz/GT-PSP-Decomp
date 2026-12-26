/* GT PSP EBOOT 0x0005A848 - organizer_request_loading_course. */
#include "race.h"

u32 organizer_request_loading_course(OrganizerHandle *h)
{
    organizer_request_loading_course_0005a7dc(h);
    return race_state_request_loading_course_000d4154(GT_LOAD_P(RaceState, GT_LOAD_P(OrganizerData, h->data)->race_state), 0);
}
