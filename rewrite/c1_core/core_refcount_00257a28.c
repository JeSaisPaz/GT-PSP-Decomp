/* GT PSP EBOOT 0x00257a28 - retain a strong reference */
#include "c1_core.h"

u32 core_refcount_00257a28(GtCoreRefObject *self)
{
    u32 old = self->strong;
    self->strong = old + 1;
    if (old == 0)
        return core_refcount_00257a08(self);
    return 1;
}
