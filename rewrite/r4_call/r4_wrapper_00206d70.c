/* GT PSP EBOOT 0x00206d70 - straight-line wrapper with 1 call(s). */
#include "r4_call.h"

u32 r4_tgt_001f5ed4(u32 a0, u32 a1, void * a2, void * a3);

u32 r4_wrapper_00206d70(u32 a0, void * a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    volatile u32 t1;
    t1 = r4_tgt_001f5ed4(a0, ((R4CallW10 *)(a1))->f_10, a2, a3);
    (void)t1;
    return a0;
}
