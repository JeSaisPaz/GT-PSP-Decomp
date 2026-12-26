/* GT PSP EBOOT 0x001fa3cc - straight-line wrapper with 2 call(s). */
#include "r4_call.h"

void r4_tgt_00213a28(s32 value);
void r4_tgt_002578b8(u32 a0, void * a1, void * a2, void * a3);

void r4_wrapper_001fa3cc(u32 a0, void * a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    r4_tgt_00213a28(a0);
    r4_tgt_002578b8(a0, a1, a2, a3);
    return;
}
