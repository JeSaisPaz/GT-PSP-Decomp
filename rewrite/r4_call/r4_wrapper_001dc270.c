/* GT PSP EBOOT 0x001dc270 - straight-line wrapper with 1 call(s). */
#include "r4_call.h"

void r4_tgt_001dc188(void * a0, u32 a1, u32 a2, void * a3);

void r4_wrapper_001dc270(void * a0, u32 a1, u32 a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    ((R4CallB20b *)(a0))->f_20b = (u8)(a2);
    ((R4CallB20a *)(a0))->f_20a = (u8)(a1);
    r4_tgt_001dc188(a0, a1, a2, a3);
    return;
}
