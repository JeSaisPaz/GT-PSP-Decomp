/* GT PSP EBOOT 0x001ecb04 - straight-line wrapper with 1 call(s). */
#include "r4_call.h"

u32 r4_tgt_0030736c(u32 a0, void * a1, void * a2, void * a3);

u32 r4_wrapper_001ecb04(u32 a0, void * a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return r4_tgt_0030736c(a0 + 0xc, a1, a2, a3);
}
