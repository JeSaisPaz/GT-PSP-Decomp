/* GT PSP EBOOT 0x00213b28 - store value at +0. */
#include "r4_core.h"

void r4_set_field_00213b28(void *self, u32 value)
{
    R4CoreDirectWord0 *view = self;
    view->f_00 = value;
}
