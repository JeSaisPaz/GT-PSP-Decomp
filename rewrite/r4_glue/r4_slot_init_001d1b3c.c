/* GT PSP EBOOT 0x001d1b3c - initialise the static word at 0x004f11c4. */
#include "r4_glue.h"

u32 r4_tgt_0028e12c(void * a0, u32 a1, u32 a2, u32 a3);

u32 r4_slot_init_001d1b3c(void * a0, u32 a1, u32 a2, u32 a3)
{
    u32 v;
    v = r4_tgt_0028e12c(a0, a1, a2, a3);
    r4_word_004f11c4 = v;
    return v;
}
