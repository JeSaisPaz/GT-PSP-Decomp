/* GT PSP EBOOT 0x0008f638 - set display timer step in milliseconds */
#include "r1b_leaves.h"

R1bDisplayTimer *display_timer_set_step_ms_0008f638(R1bDisplayRef *self, u32 step_ms)
{
    R1bDisplayTimer *timer = GT_LOAD_P(R1bDisplayTimer, self->timer);
    void *result = (u8 *)timer + 0x10000u;
    timer->step_ms = step_ms;
    return result;
}
