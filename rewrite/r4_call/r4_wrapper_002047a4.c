/* GT PSP EBOOT 0x002047a4 - straight-line wrapper with 1 call(s). */
#include "r4_call.h"

u32 r4_tgt_002046b0(u32 a0, u32 a1, u32 a2, void * a3);

u32 r4_wrapper_002047a4(u32 a0, u32 a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return r4_tgt_002046b0(a0, a1, 0xffffffff, a3);
}
