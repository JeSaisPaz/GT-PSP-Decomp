/* GT PSP EBOOT 0x001ecb0c - straight-line wrapper with 1 call(s). */
#include "r4_call.h"

u32 r4_tgt_00307428(u32 a0, void * a1, void * a2, void * a3);

u32 r4_wrapper_001ecb0c(u32 a0, void * a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    volatile u32 t1;
    t1 = r4_tgt_00307428(a0 + 0xc, a1, a2, a3);
    (void)t1;
  return (u8) (t1);
}
