/* GT PSP EBOOT 0x001f1748 - straight-line wrapper with 2 call(s). */
#include "r4_call.h"

u32 r4_tgt_001f1574(u32 a0, u32 a1, void * a2, void * a3);
u32 r4_tgt_001fb120(u32 a0, void * a1, void * a2, void * a3);

u32 r4_wrapper_001f1748(u32 a0, u32 a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    volatile u32 t1;
    t1 = r4_tgt_001fb120(a0, r4_data_004f2ed8, a2, a3);
    (void)t1;
    return r4_tgt_001f1574(a0, a1, a2, a3);
}
