/* GT PSP EBOOT 0x00255358 - straight-line wrapper with 2 call(s). */
#include "r4_call.h"

u32 r4_tgt_0024eab0(u32 a0, void * a1, void * a2, void * a3);
u32 r4_tgt_0025526c(u32 a0, u32 a1, void * a2, void * a3);

u32 r4_wrapper_00255358(u32 a0, u32 a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    volatile u32 t1;
    t1 = r4_tgt_0024eab0(a0, r4_data_004f2ed8, a2, a3);
    (void)t1;
    return r4_tgt_0025526c(a0, a1, a2, a3);
}
