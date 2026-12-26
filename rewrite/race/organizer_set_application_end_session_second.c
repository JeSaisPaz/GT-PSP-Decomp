/* GT PSP EBOOT 0x0005A9EC - organizer_set_application_end_session_second. */
#include "race.h"

void organizer_set_application_end_session_second(OrganizerHandle *h, u32 seconds)
{
    race_state_set_end_session_second_000d6d14(GT_LOAD_P(RaceState, GT_LOAD_P(OrganizerData, h->data)->race_state), seconds);
}
