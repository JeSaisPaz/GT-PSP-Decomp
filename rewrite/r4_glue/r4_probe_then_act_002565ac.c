/* GT PSP EBOOT 0x002565ac - probe_then_act wrapper. */
#include "r4_glue.h"

u32 r4_tgt_00256490(void * a0, void * a1, u32 a2, u32 a3);
u32 r4_tgt_00257ad8(void * a0, u32 a1, u32 a2, u32 a3);
u32 r4_tgt_00272f20(u32 a0, u32 a1, u32 a2, u32 a3);

u32 r4_probe_then_act_002565ac(void * self, void * arg, u32 a2, u32 a3)
{
    void *s = self;
    void *a = arg;
    u32 record = ((R4GlueW0 *)(a))->f_0;
    u32 found;
    if (record != 0u) {
        found = r4_tgt_00256490(s, a, a2, a3);
        if (r4_tgt_00272f20(record, found, a2, a3) != 0u) {
            (void)r4_tgt_00257ad8(s, ((R4GlueW0 *)(a))->f_0, a2, a3);
            return 1u;
        }
    }
    return 0u;
}
