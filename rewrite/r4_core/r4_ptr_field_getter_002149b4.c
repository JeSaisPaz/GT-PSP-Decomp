/* GT PSP EBOOT 0x002149b4 - load self+96, then its +240 word. */
#include "r4_core.h"

u32 r4_ptr_field_getter_002149b4(void *self)
{
    const R4CorePtrAt96 *view = self;
    const R4CoreWord240 *inner = GT_LOAD_P(void, view->pointee);
    return inner->f_240;
}
