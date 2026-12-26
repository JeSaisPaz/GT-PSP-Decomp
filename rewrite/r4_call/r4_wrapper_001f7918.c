/* GT PSP EBOOT 0x001f7918 - straight-line wrapper with 1 call(s). */
#include "r4_call.h"

void r4_tgt_00209658(void *object);

void r4_wrapper_001f7918(void * a0, void * a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    r4_tgt_00209658(a0);
    GT_STORE_P(((R4CallP38 *)(a0))->f_38 , r4_data_004c3c18);
    GT_STORE_P(((R4CallP0 *)(a0))->f_0 , r4_data_004c39c0);
}
