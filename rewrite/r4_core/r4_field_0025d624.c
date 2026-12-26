/* GT PSP EBOOT 0x0025d624 - load word at +48. */
#include "r4_core.h"

u32 r4_field_0025d624(void *self)
{
    const R4CoreDirectWord30 *view = self;
    return view->f_30;
}
