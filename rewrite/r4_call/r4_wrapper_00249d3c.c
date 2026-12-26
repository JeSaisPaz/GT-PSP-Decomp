/* GT PSP EBOOT 0x00249d3c - straight-line wrapper with 1 call(s). */
#include "r4_call.h"

u32 r4_tgt_002f2ce0(u32 a0, u32 a1, void * a2, void * a3);

u32 r4_wrapper_00249d3c(void * a0, void * a1, void * a2, void * a3)
{
    (void)a1;
    (void)a2;
    (void)a3;
    return r4_tgt_002f2ce0(*(u32 *)(GT_LOAD_P(void, *(GT_PTR32(void) *)((void *)a0 + 8)) + 0x18), 0, a2, a3);
}
