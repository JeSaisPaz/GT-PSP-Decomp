/* GT PSP EBOOT 0x002173b8 - straight-line wrapper with 1 call(s). */
#include "r4_call.h"

u32 r4_tgt_002c6ffc(void * a0, u32 a1, u32 a2, void * a3);

u32 r4_wrapper_002173b8(void * a0, u32 a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return r4_tgt_002c6ffc(a0, ((R4CallW8 *)(a0))->f_8, a1, a3);
}
