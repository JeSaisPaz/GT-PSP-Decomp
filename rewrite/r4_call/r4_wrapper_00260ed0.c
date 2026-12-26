/* GT PSP EBOOT 0x00260ed0 - straight-line wrapper with 1 call(s). */
#include "r4_call.h"

void r4_tgt_00271a88(void *source_object);

void r4_wrapper_00260ed0(void * a0, void * a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    GT_STORE_P(((R4CallP0 *)(a0))->f_0 , r4_data_004ce908);
    r4_tgt_00271a88((u8 *)a0 + 8);
    GT_STORE_P(((R4CallP0 *)(a0))->f_0 , r4_data_004cf638);
}
