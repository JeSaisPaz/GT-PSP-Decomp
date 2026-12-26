/* GT PSP EBOOT 0x0008f244 - set display timer callback */
#include "r1b_leaves.h"

void display_timer_set_callback_0008f244(R1bDisplayTimer *self, void *callback, void *callback_arg)
{
    GT_STORE_P(self->callback , callback);
    GT_STORE_P(self->callback_arg , callback_arg);
}
