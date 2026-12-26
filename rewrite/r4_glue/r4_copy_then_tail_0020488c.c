/* GT PSP EBOOT 0x0020488c - copy_then_tail wrapper. */
#include "r4_glue.h"

u32 r4_tgt_001601c4(void * a0, void * a1, u32 a2, u32 a3);
void r4_tgt_002035e4(void * a0, void * a1, u32 a2, u32 a3);

void r4_copy_then_tail_0020488c(void * self, void * source, u32 a2, u32 a3)
{
    void *me = self;
    void *src = source;
    void *tgt = (u8 *)me + 0x00000130u;
    if (tgt != src) {
        (void)r4_tgt_001601c4(tgt, src, a2, a3);
        ((R4GlueW10 *)(tgt))->f_10 = ((R4GlueW10 *)(src))->f_10;
    }
    r4_tgt_002035e4(me, src, a2, a3);
    return;
}
