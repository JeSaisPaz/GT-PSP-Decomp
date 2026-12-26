/* GT PSP EBOOT 0x0005AE04 - organizer_get_game_condition. */
#include "race.h"

u8 *organizer_get_game_condition(OrganizerHandle *h)
{
    return GT_LOAD_P(OrganizerData, h->data)->game_condition;
}
