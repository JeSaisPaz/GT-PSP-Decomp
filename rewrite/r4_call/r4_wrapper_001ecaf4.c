/* GT PSP EBOOT 0x001ecaf4 - straight-line wrapper with 1 call(s). */
#include "r4_call.h"

void r4_tgt_003078cc(u32 a0, void * a1, void * a2, void * a3);

void r4_wrapper_001ecaf4(u32 a0, void * a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    r4_tgt_003078cc(a0 + 0xc, a1, a2, a3);
    return;
}
