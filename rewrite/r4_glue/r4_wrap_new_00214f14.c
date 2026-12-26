/* GT PSP EBOOT 0x00214f14 - wrap_new wrapper. */
#include "r4_glue.h"

void r4_tgt_00214eb8(u32 a0, void * a1, u32 a2, u32 a3);
u32 r4_tgt_00257c20(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_tgt_0025940c(void * a0, void * a1, u32 a2, u32 a3);

u32 r4_wrap_new_00214f14(void * self, void * a1p, u32 a2, u32 a3)
{
    void *me = self;
    void *x = a1p;
    u32 object;
    u32 slot;
    object = r4_tgt_00257c20(0x00000018u, 4u, a2, a3);
    (void)r4_tgt_00214eb8(object, x, a2, a3);
    slot = object;
    return r4_tgt_0025940c(me, &slot, a2, a3);
}
