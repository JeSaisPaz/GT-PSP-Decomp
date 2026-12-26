/* GT PSP EBOOT 0x001eca28 - straight-line wrapper with 2 call(s). */
#include "r4_call.h"

void r4_tgt_00257828(void *object);
void r4_tgt_0030706c(void * a0, void * a1, void * a2, void * a3);

void r4_wrapper_001eca28(void * a0, void * a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    r4_tgt_00257828(a0);
    GT_STORE_P(((R4CallP0 *)(a0))->f_0 , r4_data_004cba50);
    r4_tgt_0030706c((u8 *)a0 + 0x0000000cu, a1, a2, a3);
    return;
}
