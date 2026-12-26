/* GT PSP EBOOT 0x00213a0c - straight-line wrapper with 2 call(s). */
#include "r4_call.h"

void r4_tgt_002135b4(void * a0, void * a1, void * a2, void * a3);
u32 r4_tgt_00213818(void * a0, void * a1, void * a2, void * a3);

u32 r4_wrapper_00213a0c(void * a0, void * a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    r4_tgt_002135b4(a0, a1, a2, a3);
    return r4_tgt_00213818(a0, a1, a2, a3);
}
