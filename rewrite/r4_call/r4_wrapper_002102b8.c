/* GT PSP EBOOT 0x002102b8 - straight-line wrapper with 1 call(s). */
#include "r4_call.h"

u32 r4_tgt_00378830(u32 a0, u32 a1, u32 a2, void * a3);

u32 r4_wrapper_002102b8(u32 a0, void * a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return r4_tgt_00378830(a0 + 0x10d, ((R4CallW0 *)(a1))->f_0, 0x80, a3);
}
