/* GT PSP EBOOT 0x001fb088 - straight-line wrapper with 2 call(s). */
#include "r4_call.h"

u32 r4_tgt_00161854(u32 a0, void * a1, void * a2, void * a3);
u32 r4_tgt_001fafdc(u32 a0, u32 a1, void * a2, void * a3);

u32 r4_wrapper_001fb088(u32 a0, u32 a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    volatile u32 t1;
    t1 = r4_tgt_00161854(a0, r4_data_004f2ed8, a2, a3);
    (void)t1;
    return r4_tgt_001fafdc(a0, a1, a2, a3);
}
