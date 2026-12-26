/* GT PSP EBOOT 0x00260b7c - make_object wrapper. */
#include "r4_glue.h"

u32 r4_tgt_00257c14(u32 a0, u32 a1, u32 a2, u32 a3);
void r4_tgt_00260b44(u32 a0, u32 a1, u32 a2, u32 a3);

u32 r4_make_object_00260b7c(u32 a0, u32 a1, u32 a2, u32 a3)
{
    u32 x = a0 & 0xffffffffu;
    u32 object = r4_tgt_00257c14(0x0000000cu, a1, a2, a3);
    (void)r4_tgt_00260b44(object, x, a2, a3);
    return object;
}
