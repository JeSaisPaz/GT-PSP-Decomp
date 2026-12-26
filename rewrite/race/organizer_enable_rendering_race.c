/* GT PSP EBOOT 0x0005A778 - organizer_enable_rendering_race. */
#include "race.h"

void organizer_enable_rendering_race(OrganizerHandle *h)
{
    GT_LOAD_P(OrganizerData, h->data)->rendering_race = 1;
}
