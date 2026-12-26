/* GT PSP EBOOT 0x00248dd8 - straight-line wrapper with 1 call(s). */
#include "r4_call.h"

u32 r4_tgt_0024c6b8(u32 a0, void * a1, void * a2, void * a3);

void r4_wrapper_00248dd8(void * a0, void * a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    volatile u32 t1;
    t1 = r4_tgt_0024c6b8(((R4CallW78 *)(a0))->f_78, a1, a2, a3);
    (void)t1;
}
