/* GT PSP EBOOT 0x001ee3a0 - find_check_apply wrapper. */
#include "r4_glue.h"

u32 r4_tgt_001ed724(void * a0, void * a1, u32 a2, u32 a3);
u32 r4_tgt_00257ad8(void * a0, u32 a1, u32 a2, u32 a3);
u32 r4_tgt_00272f20(u32 a0, u32 a1, u32 a2, u32 a3);

u32 r4_find_check_apply_001ee3a0(void * self, void * slot, u32 a2, u32 a3)
{
    void *s = self;
    void *sl = slot;
    u32 object = ((R4GlueW0 *)(sl))->f_0;
    u32 found;
    if (object == 0u) return 0u;
    found = r4_tgt_001ed724(s, sl, a2, a3);
    if (r4_tgt_00272f20(object, found, a2, a3) == 0u) return 0u;
    (void)r4_tgt_00257ad8(s, ((R4GlueW0 *)(sl))->f_0, a2, a3);
    return 1u;
}
