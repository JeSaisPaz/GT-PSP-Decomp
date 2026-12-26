/* GT PSP EBOOT 0x00257a08 - retain a weak reference */
#include "c1_core.h"

u32 core_refcount_00257a08(GtCoreRefObject *self)
{
    self->weak = self->weak + 1;
    return 1;
}
