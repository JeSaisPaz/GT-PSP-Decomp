/* GT PSP EBOOT 0x0005A9F8 - organizer_set_no_input_limit_second. */
#include "race.h"

void organizer_set_no_input_limit_second(OrganizerHandle *h, u32 seconds)
{
    race_state_set_no_input_limit_second_000d6d54(GT_LOAD_P(RaceState, GT_LOAD_P(OrganizerData, h->data)->race_state), seconds);
}
