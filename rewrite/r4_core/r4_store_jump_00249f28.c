/* GT PSP EBOOT 0x00249f28 - store vtable 0x004cdef8, tail call 0x003322b8. */
#include "r4_core.h"

void r4_tgt_003322b8(void *self, u32 a1, u32 a2, u32 a3);

void r4_store_jump_00249f28(void *self, u32 a1, u32 a2, u32 a3)
{
    R4VtableObject *obj = self;
    GT_STORE_P(obj->vtable , r4_data_004cdef8);
    r4_tgt_003322b8(self, a1, a2, a3);
    return;
}
