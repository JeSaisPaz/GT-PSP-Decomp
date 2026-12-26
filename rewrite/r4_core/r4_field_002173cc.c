/* GT PSP EBOOT 0x002173cc - load word at +20. */
#include "r4_core.h"

u32 r4_field_002173cc(void *self)
{
    const R4CoreDirectWord14 *view = self;
    return view->f_14;
}
