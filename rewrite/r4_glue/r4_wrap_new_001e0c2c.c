/* GT PSP EBOOT 0x001e0c2c - wrap_new wrapper. */
#include "r4_glue.h"

u32 r4_tgt_001fa2d8(void * a0, void * a1, u32 a2, u32 a3);
void r4_tgt_0020e534(u32 a0, void * a1, u32 a2, u32 a3);
u32 r4_tgt_00257c20(u32 a0, u32 a1, u32 a2, u32 a3);

u32 r4_wrap_new_001e0c2c(void * self, void * a1p, u32 a2, u32 a3)
{
    void *me = self;
    void *x = a1p;
    u32 object;
    u32 slot;
    object = r4_tgt_00257c20(0x00000028u, 4u, a2, a3);
    (void)r4_tgt_0020e534(object, x, a2, a3);
    slot = object;
    return r4_tgt_001fa2d8(me, &slot, a2, a3);
}
