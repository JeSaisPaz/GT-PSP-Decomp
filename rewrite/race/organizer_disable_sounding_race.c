/* GT PSP EBOOT 0x0005A7B8 - organizer_disable_sounding_race. */
#include "race.h"

void organizer_disable_sounding_race(OrganizerHandle *h)
{
    void *target = GT_LOAD_P(void, GT_LOAD_P(OrganizerData, h->data)->sound_target);
    if (target == 0)
        return;
    sound_target_set_enabled_002b4858(target, 0);
}
