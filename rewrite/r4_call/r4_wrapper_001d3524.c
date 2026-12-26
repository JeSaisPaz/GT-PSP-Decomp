/* GT PSP EBOOT 0x001d3524 - straight-line wrapper with 1 call(s). */
#include "r4_call.h"

void r4_tgt_001d3300(u32 a0, u32 a1, void * a2, void * a3);

void r4_wrapper_001d3524(void * a0, void * a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    r4_tgt_001d3300(1, 0xffff, a2, a3);
    return;
}
