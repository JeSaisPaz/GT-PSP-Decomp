/* GT PSP EBOOT 0x001d4a54 - straight-line wrapper with 1 call(s). */
#include "r4_call.h"

u32 r4_tgt_0020bd20(u32 a0, void * a1, void * a2, void * a3);

u32 r4_wrapper_001d4a54(u32 a0, void * a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return r4_tgt_0020bd20(a0, r4_data_004f2ed8, a2, a3);
}
