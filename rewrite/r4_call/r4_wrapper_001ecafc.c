/* GT PSP EBOOT 0x001ecafc - straight-line wrapper with 1 call(s). */
#include "r4_call.h"

void r4_tgt_00307630(u32 a0, void * a1, void * a2, void * a3);

void r4_wrapper_001ecafc(u32 a0, void * a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    r4_tgt_00307630(a0 + 0xc, a1, a2, a3);
    return;
}
