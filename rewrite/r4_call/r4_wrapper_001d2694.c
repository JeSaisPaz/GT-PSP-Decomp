/* GT PSP EBOOT 0x001d2694 - straight-line wrapper with 1 call(s). */
#include "r4_call.h"

void r4_tgt_00179548(void * a0, void * a1, void * a2, void * a3);

void r4_wrapper_001d2694(void * a0, void * a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    GT_STORE_P(((R4CallP0 *)(a0))->f_0 , r4_data_004cb440);
    r4_tgt_00179548(a0, a1, a2, a3);
    return;
}
