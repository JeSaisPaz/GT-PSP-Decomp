/* GT PSP EBOOT 0x00241110 - reset vtable 0x004ba340, member dtor at +0, tail 0x002740b0. */
#include "r4_core.h"

void r4_tgt_0024055c(void *a0, u32 a1, u32 a2, u32 a3);
u32 r4_tgt_002740b0(void *a0, u32 a1, u32 a2, u32 a3);

u32 r4_destroy_00241110(void *self, u32 a1, u32 a2, u32 a3)
{
    R4VtableObject *obj = self;
    GT_STORE_P(obj->vtable , r4_data_004ba340);
    (void)r4_tgt_0024055c(self, a1, a2, a3);
    return r4_tgt_002740b0(self, a1, a2, a3);
}
