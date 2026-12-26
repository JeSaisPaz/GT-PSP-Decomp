/* GT PSP EBOOT 0x002605ec - straight-line wrapper with 1 call(s). */
#include "r4_call.h"

u32 r4_tgt_002604fc(void * a0, u32 a1, u32 a2, void * a3);

void r4_wrapper_002605ec(void * a0, u32 a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    volatile u32 t1;
    t1 = r4_tgt_002604fc(a0, 0x1c, a1, a3);
    (void)t1;
    GT_STORE_P(((R4CallP0 *)(a0))->f_0 , r4_data_004cecf0);
}
