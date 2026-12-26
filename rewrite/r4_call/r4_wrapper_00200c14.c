/* GT PSP EBOOT 0x00200c14 - straight-line wrapper with 1 call(s). */
#include "r4_call.h"

u32 r4_tgt_0020c5b8(void * a0, void * a1, void * a2, void * a3);

u32 r4_wrapper_00200c14(void * a0, void * a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    volatile u32 t1;
    t1 = r4_tgt_0020c5b8(a0, a1, a2, a3);
    (void)t1;
    ((R4CallWb4 *)(a0))->f_b4 = 0;
  return t1;
}
