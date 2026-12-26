/* GT PSP EBOOT 0x0008f230 - clear display timer countdown */
#include "r1b_leaves.h"

u32 display_timer_clear_countdown_0008f230(R1bDisplayTimer *self)
{
    self->active = 0;
    self->time_left = 0.0f;
    return 0x10000u;
}
