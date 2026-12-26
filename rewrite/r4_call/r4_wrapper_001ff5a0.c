/* GT PSP EBOOT 0x001ff5a0 - straight-line wrapper with 1 call(s). */
#include "r4_call.h"

void r4_tgt_001feb98(void *object);

void r4_wrapper_001ff5a0(void * a0, void * a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    r4_tgt_001feb98(a0);
    GT_STORE_P(((R4CallP38 *)(a0))->f_38 , r4_data_004b7300);
    GT_STORE_P(((R4CallP0 *)(a0))->f_0 , r4_data_004b70a8);
}
