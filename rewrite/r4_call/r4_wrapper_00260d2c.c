/* GT PSP EBOOT 0x00260d2c - straight-line wrapper with 1 call(s). */
#include "r4_call.h"

u32 r4_tgt_00257b84(void * a0, u32 a1, void * a2, void * a3);

u32 r4_wrapper_00260d2c(void * a0, void * a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    GT_STORE_P(((R4CallP0 *)(a0))->f_0 , r4_data_004cf638);
    return r4_tgt_00257b84(a0, 0xc, a2, a3);
}
