/* GT PSP EBOOT 0x00061f30 - OrganizerPause clear init callbacks */
#include "r1b_leaves.h"

void organizer_pause_clear(OrganizerPause *self)
{
    self->init_04 = 0;
    self->init_08 = 0;
    self->init_0c = 0;
    self->init_10 = 0;
}
