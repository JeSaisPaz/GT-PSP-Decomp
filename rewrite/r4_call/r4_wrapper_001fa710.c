/* GT PSP EBOOT 0x001fa710 - straight-line wrapper with 1 call(s). */
#include "r4_call.h"

void r4_tgt_001fa61c(u32 a0, u32 a1, void * a2, void * a3);

void r4_wrapper_001fa710(void * a0, void * a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    r4_tgt_001fa61c(1, 0xffff, a2, a3);
    return;
}
