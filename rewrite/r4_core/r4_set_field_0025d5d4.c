/* GT PSP EBOOT 0x0025d5d4 - store value at +80. */
#include "r4_core.h"

void r4_set_field_0025d5d4(void *self, u32 value)
{
    R4CoreDirectWord50 *view = self;
    view->f_50 = value;
}
