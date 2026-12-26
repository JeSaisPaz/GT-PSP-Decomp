/* GT PSP EBOOT 0x00257898 - straight-line wrapper with 1 call(s). */
#include "r4_call.h"

u32 r4_tgt_00257c54(void * a0, u32 a1, u32 a2, void * a3);

u32 r4_wrapper_00257898(void * a0, void * a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    GT_STORE_P(((R4CallP0 *)(a0))->f_0 , r4_data_004ce318);
    return r4_tgt_00257c54(a0, 0xc, 4, a3);
}
