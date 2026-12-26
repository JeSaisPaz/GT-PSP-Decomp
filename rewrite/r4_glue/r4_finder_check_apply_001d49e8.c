/* GT PSP EBOOT 0x001d49e8 - finder_check_apply wrapper. */
#include "r4_glue.h"

u32 r4_tgt_001d4380(void * a0, void * a1, void * a2, void * a3);
u32 r4_tgt_00257ad8(void * a0, u32 a1, void * a2, void * a3);
u32 r4_tgt_00272f20(u32 a0, u32 a1, void * a2, void * a3);

u32 r4_finder_check_apply_001d49e8(void * a0, void * a1, void * a2, void * a3)
{
    void *p0 = a0;
    void *p1 = a1;
    void *p2 = a2;
    void *p3 = a3;
    u32 s0 = ((R4GlueW0 *)(p1))->f_0;
    u32 t;
    if (s0 == 0u) return 0u;
    t = r4_tgt_001d4380(p0, p1, p2, p3);
    if (r4_tgt_00272f20(s0, t, p2, p3) == 0u) return 0u;
    (void)r4_tgt_00257ad8(p0, ((R4GlueW0 *)(p1))->f_0, p2, p3);
    return 1u;
}
