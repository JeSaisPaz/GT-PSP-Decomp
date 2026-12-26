/* GT PSP EBOOT 0x001e9128 - assign_from_holder wrapper. */
#include "r4_glue.h"

u32 r4_tgt_001e8fa8(void * a0, u32 a1, u32 a2, u32 a3);
u32 r4_tgt_002579ec(void * a0, void * a1, u32 a2, u32 a3);
u32 r4_tgt_00257ad8(void * a0, u32 a1, u32 a2, u32 a3);
void r4_tgt_00272aa0(void * a0, void * a1, u32 a2, u32 a3);
u32 r4_tgt_00272f20(u32 a0, u32 a1, u32 a2, u32 a3);

u32 r4_assign_from_holder_001e9128(void * dest, void * source, u32 a2, u32 a3)
{
    void *d = dest;
    void *src = source;
    u32 made = 0u;
    u32 object = ((R4GlueW0 *)(src))->f_0;
    u32 handle;
    u32 moved;
    if (object == 0u) {
        (void)r4_tgt_00257ad8(d, 0u, a2, a3);
        return 1u;
    }
    handle = r4_tgt_001e8fa8(d, 0u, a2, a3);
    if (r4_tgt_00272f20(object, handle, a2, a3) != 0u) {
        (void)r4_tgt_00257ad8(d, ((R4GlueW0 *)(src))->f_0, a2, a3);
        return 1u;
    }
    (void)r4_tgt_00272aa0(&made, src, a2, a3);
    moved = 0u;
    if (made != 0u) {
        (void)r4_tgt_00257ad8(d, made, a2, a3);
        moved = 1u;
    }
    (void)r4_tgt_002579ec(&made, src, a2, a3);
    return moved;
}
