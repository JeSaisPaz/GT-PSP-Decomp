/* GT PSP EBOOT 0x0020f654 - straight-line wrapper with 2 call(s). */
#include "r4_call.h"

u32 r4_tgt_00330888(void * a0, u32 a1, void * a2, void * a3);
u32 r4_tgt_00330b24(void * a0, u32 a1, void * a2, void * a3);

u32 r4_wrapper_0020f654(void * a0, u32 a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    volatile u32 t1;
    t1 = r4_tgt_00330888((u8 *)a0 + 0x10, a1, a2, a3);
    (void)t1;
    ((R4CallB1f6 *)(a0))->f_1f6 = (u8)(a1);
    return r4_tgt_00330b24((u8 *)a0 + 0x10, a1, a2, a3);
}
