/* GT PSP EBOOT 0x002560c8 - holder_cast wrapper. */
#include "r4_glue.h"

u32 r4_tgt_00255fc8(void * a0, u32 a1, u32 a2, u32 a3);
u32 r4_tgt_002579ec(void * a0, void * a1, u32 a2, u32 a3);
u32 r4_tgt_00257ad8(void * a0, u32 a1, u32 a2, u32 a3);
void r4_tgt_00272aa0(void * a0, u32 a1, u32 a2, u32 a3);
u32 r4_tgt_00272f20(u32 a0, u32 a1, u32 a2, u32 a3);

u32 r4_holder_cast_002560c8(void * out, void * source, u32 a2, u32 a3)
{
    void *o = out;
    void *src = source;
    u32 made = 0u;
    u32 object = ((R4GlueW0 *)(src))->f_0;
    u32 cls;
    u32 holds;
    if (object == 0u) {
        (void)r4_tgt_00257ad8(o, 0u, a2, a3);
        return 1u;
    }
    cls = r4_tgt_00255fc8(o, 0u, a2, a3);
    if (r4_tgt_00272f20(object, cls, a2, a3) != 0u) {
        (void)r4_tgt_00257ad8(o, ((R4GlueW0 *)(src))->f_0, a2, a3);
        return 1u;
    }
    (void)r4_tgt_00272aa0(&made, cls, a2, a3);
    holds = 0u;
    if (made != 0u) {
        (void)r4_tgt_00257ad8(o, made, a2, a3);
        holds = 1u;
    }
    (void)r4_tgt_002579ec(&made, src, a2, a3);
    return holds;
}
