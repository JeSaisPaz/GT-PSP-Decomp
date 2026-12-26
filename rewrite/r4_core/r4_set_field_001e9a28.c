/* GT PSP EBOOT 0x001e9a28 - store value at +612. */
#include "r4_core.h"

void r4_set_field_001e9a28(void *self, u32 value)
{
    R4CoreDirectWord264 *view = self;
    view->f_264 = value;
}
