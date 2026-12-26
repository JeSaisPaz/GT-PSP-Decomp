/* GT PSP EBOOT 0x001dc27c - straight-line wrapper with 1 call(s). */
#include "r4_call.h"

void r4_tgt_001dc188(void * a0, u32 a1, u32 a2, void * a3);

void r4_wrapper_001dc27c(void * a0, u32 a1, u32 a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    ((R4CallB209 *)(a0))->f_209 = (u8)(a2);
    ((R4CallB208 *)(a0))->f_208 = (u8)(a1);
    r4_tgt_001dc188(a0, a1, a2, a3);
    return;
}
