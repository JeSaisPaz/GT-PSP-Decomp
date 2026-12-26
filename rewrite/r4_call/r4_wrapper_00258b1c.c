/* GT PSP EBOOT 0x00258b1c - straight-line wrapper with 1 call(s). */
#include "r4_call.h"

void r4_tgt_00257e8c(u32 a0, u32 a1, void * a2, void * a3);

void r4_wrapper_00258b1c(void * a0, void * a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    r4_tgt_00257e8c(1, 0xffff, a2, a3);
    return;
}
