/* GT PSP EBOOT 0x0008f62c - display timer set field +0x2c */
#include "r1b_leaves.h"

u32 display_timer_set_field_2c_0008f62c(R1bDisplayTimer *self)
{
    self->field_2c = 1;
    return 1u;
}
