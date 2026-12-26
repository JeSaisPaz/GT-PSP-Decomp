/* GT PSP EBOOT 0x002492d4 - straight-line wrapper with 1 call(s). */
#include "r4_call.h"

u32 r4_tgt_0024c758(u32 a0, void * a1, void * a2, void * a3);

s32 r4_wrapper_002492d4(void * a0, void * a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    volatile u32 t1;
    t1 = r4_tgt_0024c758(((R4CallW78 *)(a0))->f_78, a1, a2, a3);
    (void)t1;
  return t1;
}
