/* GT PSP EBOOT 0x00251fa0 - straight-line wrapper with 1 call(s). */
#include "r4_call.h"

u32 r4_tgt_0026e654(void * a0, void * a1, void * a2, void * a3);

u32 r4_wrapper_00251fa0(void * a0, void * a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    GT_STORE_P(((R4CallP0 *)(a0))->f_0 , r4_data_004ce0c0);
    return r4_tgt_0026e654(a0, a1, a2, a3);
}
