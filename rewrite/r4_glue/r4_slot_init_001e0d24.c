/* GT PSP EBOOT 0x001e0d24 - initialise the static word at 0x004f164c. */
#include "r4_glue.h"

u32 r4_tgt_0028e12c(void * a0, u32 a1, u32 a2, u32 a3);

u32 r4_slot_init_001e0d24(void * a0, u32 a1, u32 a2, u32 a3)
{
    u32 v;
    v = r4_tgt_0028e12c(a0, a1, a2, a3);
    r4_word_004f164c = v;
    return v;
}
