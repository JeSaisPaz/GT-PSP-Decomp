/* GT PSP EBOOT 0x001fa3f4 - store vtable 0x004cbd98, tail call 0x00257b5c. */
#include "r4_core.h"

void r4_tgt_00257b5c(void *self, u32 a1, u32 a2, u32 a3);

void r4_store_jump_001fa3f4(void *self, u32 a1, u32 a2, u32 a3)
{
    R4VtableObject *obj = self;
    GT_STORE_P(obj->vtable , r4_data_004cbd98);
    r4_tgt_00257b5c(self, a1, a2, a3);
}
