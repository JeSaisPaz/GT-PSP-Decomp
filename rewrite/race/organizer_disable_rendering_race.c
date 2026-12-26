/* GT PSP EBOOT 0x0005A788 - organizer_disable_rendering_race. */
#include "race.h"

void organizer_disable_rendering_race(OrganizerHandle *h)
{
    GT_LOAD_P(OrganizerData, h->data)->rendering_race = 0;
}
