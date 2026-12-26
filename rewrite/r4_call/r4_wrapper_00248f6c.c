/* GT PSP EBOOT 0x00248f6c - straight-line wrapper with 1 call(s). */
#include "r4_call.h"

u32 r4_tgt_0024cb8c(void * a0, void * a1, void * a2, void * a3);

u32 r4_wrapper_00248f6c(void * a0, void * a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    ((R4CallW74 *)(a0))->f_74 = ((R4CallW75 *)(a0))->f_75;
    return r4_tgt_0024cb8c(a0, a1, a2, a3);
}
