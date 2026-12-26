/* GT PSP EBOOT 0x002157f0 - load word at +12. */
#include "r4_core.h"

u32 r4_field_002157f0(void *self)
{
    const R4CoreDirectWords0c10 *view = self;
    return view->f_0c;
}
