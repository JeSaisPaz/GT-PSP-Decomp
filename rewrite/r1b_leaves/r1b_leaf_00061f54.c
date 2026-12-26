/* GT PSP EBOOT 0x00061f54 - OrganizerPause mark unavailable */
#include "r1b_leaves.h"

u32 organizer_pause_set_unavailable(OrganizerPause *self)
{
    self->unavailable = 1;
    return 1u;
}
