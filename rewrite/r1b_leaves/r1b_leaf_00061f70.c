/* GT PSP EBOOT 0x00061f70 - OrganizerPause mark driver display */
#include "r1b_leaves.h"

u32 organizer_pause_set_driver_disp(OrganizerPause *self)
{
    self->driver_disp = 1;
    return 1u;
}
