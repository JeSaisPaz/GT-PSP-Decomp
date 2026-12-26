/* GT PSP EBOOT 0x0020e8e0 - store a2 at +16 and a1 at +12. */
#include "r4_core.h"

void r4_set_two_fields_0020e8e0(void *self, u32 a1, u32 a2)
{
    R4CoreDirectWords0c10 *view = self;
    view->f_10 = a2;
    view->f_0c = a1;
}
