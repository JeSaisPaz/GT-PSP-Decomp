/* GT PSP EBOOT 0x0025b47c - straight-line wrapper with 1 call(s). */
#include "r4_call.h"

void r4_tgt_002742d8(void *source_object, void *source);

void r4_wrapper_0025b47c(void * a0, void * a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    r4_tgt_002742d8(a0, a1);
    ((R4CallW14 *)(a0))->f_14 = ((R4CallW14 *)(a1))->f_14;
    GT_STORE_P(((R4CallP0 *)(a0))->f_0 , r4_data_004b9fd0);
}
