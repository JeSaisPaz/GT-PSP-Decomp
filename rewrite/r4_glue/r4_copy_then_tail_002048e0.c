/* GT PSP EBOOT 0x002048e0 - copy_then_tail wrapper. */
#include "r4_glue.h"

u32 r4_tgt_001601c4(void * a0, void * a1, u32 a2, u32 a3);
void r4_tgt_0020361c(void * a0, void * a1, u32 a2, u32 a3);

void r4_copy_then_tail_002048e0(void * self, void * source, u32 a2, u32 a3)
{
    void *me = self;
    void *src = source;
    void *tgt = (u8 *)me + 0x00000160u;
    if (tgt != src) {
        (void)r4_tgt_001601c4(tgt, src, a2, a3);
        ((R4GlueW10 *)(tgt))->f_10 = ((R4GlueW10 *)(src))->f_10;
    }
    r4_tgt_0020361c(me, src, a2, a3);
    return;
}
