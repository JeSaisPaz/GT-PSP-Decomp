/* GT PSP EBOOT 0x0005A91C - organizer_has_loading_car_done. */
#include "race.h"

u32 organizer_has_loading_car_done(OrganizerHandle *h)
{
    return (u8) (race_state_loading_car_done_000d3ff8(GT_LOAD_P(RaceState, GT_LOAD_P(OrganizerData, h->data)->race_state)) != 0);
}
