/* GT PSP EBOOT 0x001f1948 - wrap_new2 wrapper. */
#include "r4_glue.h"

u32 r4_tgt_001f1918(u32 a0, void * a1, u32 a2, u32 a3);
u32 r4_tgt_001fb120(void * a0, void * a1, u32 a2, u32 a3);
u32 r4_tgt_00257c20(u32 a0, u32 a1, u32 a2, u32 a3);

u32 r4_wrap_new2_001f1948(void * self, void * a1p, u32 a2, u32 a3)
{
    void *me = self;
    void *x = a1p;
    u32 y = a2;
    u32 object;
    u32 slot;
    object = r4_tgt_00257c20(0x00000024u, 4u, y, a3);
    (void)r4_tgt_001f1918(object, x, y, a3);
    slot = object;
    return r4_tgt_001fb120(me, &slot, y, a3);
}
