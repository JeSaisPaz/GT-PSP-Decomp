/* GT PSP EBOOT 0x0025cc4c - straight-line wrapper with 1 call(s). */
#include "r4_call.h"

void r4_tgt_0025cbfc(u32 a0, u32 a1, void * a2, void * a3);

void r4_wrapper_0025cc4c(void * a0, void * a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    r4_tgt_0025cbfc(1, 0xffff, a2, a3);
    return;
}
