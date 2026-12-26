/* GT PSP EBOOT 0x00215134 - delete_object wrapper. */
#include "r4_glue.h"

u32 r4_tgt_002579ec(void * a0, u32 a1, u32 a2, u32 a3);
u32 r4_tgt_00257b84(void * a0, u32 a1, u32 a2, u32 a3);
u32 r4_tgt_00257c54(void * a0, u32 a1, u32 a2, u32 a3);
void r4_tgt_00259638(void * a0, u32 a1, u32 a2, u32 a3);

u32 r4_delete_object_00215134(void * self, u32 a1, u32 a2, u32 a3)
{
    void *me = self;
    GT_STORE_P(((R4GlueP0 *)(me))->f_0 , r4_data_004cc618);
    (void)r4_tgt_002579ec((u8 *)me + 0x00000014u, a1, a2, a3);
    (void)r4_tgt_00259638(me, a1, a2, a3);
    if (1) return r4_tgt_00257c54(me, 24u, 4u, a3);
    return r4_tgt_00257b84(me, 16u, a2, a3);
}
