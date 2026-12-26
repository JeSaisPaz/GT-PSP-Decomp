/* GT PSP EBOOT 0x0005A734 - organizer_set_window_max. */
#include "race.h"

void organizer_set_window_max(OrganizerHandle *h, s32 value)
{
    camera_set_window_max_00113f54(&GT_LOAD_P(OrganizerData, h->data)->camera, value);
}
