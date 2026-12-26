/* GT PSP EBOOT 0x001fa390 - straight-line wrapper with 2 call(s). */
#include "r4_call.h"

void r4_tgt_00257b5c(void *object);
u32 r4_tgt_00257c54(void * a0, u32 a1, u32 a2, void * a3);

u32 r4_wrapper_001fa390(void * a0, void * a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    GT_STORE_P(((R4CallP0 *)(a0))->f_0 , r4_data_004cbd98);
    r4_tgt_00257b5c(a0);
    return r4_tgt_00257c54(a0, 0x14, 4, a3);
}
