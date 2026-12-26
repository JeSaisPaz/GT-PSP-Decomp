/* GT PSP EBOOT 0x0020e834 - straight-line wrapper with 2 call(s). */
#include "r4_call.h"

u32 r4_tgt_001e0c98(void * a0, void * a1, void * a2, void * a3);
void r4_tgt_0020e56c(void *object);

u32 r4_wrapper_0020e834(void * a0, void * a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    GT_STORE_P(((R4CallP0 *)(a0))->f_0 , r4_data_004cc3e0);
    r4_tgt_0020e56c(a0);
    return r4_tgt_001e0c98(a0, a1, a2, a3);
}
