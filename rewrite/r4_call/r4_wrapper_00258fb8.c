/* GT PSP EBOOT 0x00258fb8 - straight-line wrapper with 2 call(s). */
#include "r4_call.h"

void r4_tgt_0026572c(void * a0, u32 a1, void * a2, void * a3);
void r4_tgt_00272acc(void *source_object);

void r4_wrapper_00258fb8(void * a0, u32 a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    r4_tgt_00272acc(a0);
    GT_STORE_P(((R4CallP0 *)(a0))->f_0 , r4_data_004c7870);
    r4_tgt_0026572c((u8 *)a0 + 0x00000014u, a1, a2, a3);
    return;
}
