/* GT PSP EBOOT 0x0008f6c0 - display timer time left */
#include "r1b_leaves.h"

float display_timer_time_left_0008f6c0(R1bDisplayRef *self)
{
    return GT_LOAD_P(R1bDisplayTimer, self->timer)->time_left;
}
