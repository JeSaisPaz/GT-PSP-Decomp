/* GT PSP EBOOT 0x0024ae08 - straight-line wrapper with 1 call(s). */
#include "r4_call.h"

void r4_tgt_0024a6f4(void * a0, u32 a1, u32 a2, void * a3);

void r4_wrapper_0024ae08(void * a0, u32 a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    ((R4CallWa0 *)(a0))->f_a0 = 0;
    r4_tgt_0024a6f4(a0, 1, a1 & 0xff, a3);
    return;
}
