/* GT PSP EBOOT 0x0024e1ec - straight-line wrapper with 1 call(s). */
#include "r4_call.h"

void r4_tgt_0024e19c(u32 a0, u32 a1, void * a2, void * a3);

void r4_wrapper_0024e1ec(void * a0, void * a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    r4_tgt_0024e19c(1, 0xffff, a2, a3);
    return;
}
