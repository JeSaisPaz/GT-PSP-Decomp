/* GT PSP EBOOT 0x001fb250 - straight-line wrapper with 1 call(s). */
#include "r4_call.h"

void r4_tgt_001b66cc(u32 a0, u32 a1, void * a2, void * a3);

void r4_wrapper_001fb250(u32 a0, u32 a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    r4_tgt_001b66cc(a1, a0 + 0x78, a2, a3);
    return;
}
