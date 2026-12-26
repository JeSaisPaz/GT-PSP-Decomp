/* GT PSP EBOOT 0x00260aec - straight-line wrapper with 2 call(s). */
#include "r4_call.h"

u32 r4_tgt_00257b84(void * a0, u32 a1, void * a2, void * a3);
u32 r4_tgt_00260554(void * a0, void * a1, void * a2, void * a3);

u32 r4_wrapper_00260aec(void * a0, void * a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    GT_STORE_P(((R4CallP0 *)(a0))->f_0 , r4_data_004ce8e0);
    volatile u32 t1;
    t1 = r4_tgt_00260554(a0, a1, a2, a3);
    (void)t1;
    return r4_tgt_00257b84(a0, 0xc, a2, a3);
}
