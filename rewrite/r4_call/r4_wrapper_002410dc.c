/* GT PSP EBOOT 0x002410dc - straight-line wrapper with 2 call(s). */
#include "r4_call.h"

void r4_tgt_0024055c(void *value);
u32 r4_tgt_002740b0(void * a0, void * a1, void * a2, void * a3);

u32 r4_wrapper_002410dc(void * a0, void * a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    GT_STORE_P(((R4CallP0 *)(a0))->f_0 , r4_data_004ba340);
    r4_tgt_0024055c(a0);
    return r4_tgt_002740b0(a0, a1, a2, a3);
}
