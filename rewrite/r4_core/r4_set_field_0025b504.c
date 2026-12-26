/* GT PSP EBOOT 0x0025b504 - store value at +20. */
#include "r4_core.h"

void r4_set_field_0025b504(void *self, u32 value)
{
    R4CoreDirectWord14 *view = self;
    view->f_14 = value;
}
