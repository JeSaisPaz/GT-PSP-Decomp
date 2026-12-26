/* GT PSP EBOOT 0x002084c8 - initialise the static word at 0x004f2010. */
#include "r4_glue.h"

u32 r4_tgt_0028e12c(void * a0, u32 a1, u32 a2, u32 a3);

u32 r4_slot_init_002084c8(void * a0, u32 a1, u32 a2, u32 a3)
{
    u32 v;
    v = r4_tgt_0028e12c(a0, a1, a2, a3);
    r4_word_004f2010 = v;
    return v;
}
