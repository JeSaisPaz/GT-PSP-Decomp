/* GT PSP EBOOT 0x0005A728 - organizer_window_max. */
#include "race.h"

u32 organizer_window_max(OrganizerHandle *h)
{
    return camera_window_max_00113840(&GT_LOAD_P(OrganizerData, h->data)->camera);
}
