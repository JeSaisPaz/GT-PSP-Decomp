/* GT PSP EBOOT 0x0024bf20 - straight-line wrapper with 1 call(s). */
#include "r4_call.h"

u32 r4_tgt_00331254(u32 a0, u32 a1, void * a2, void * a3);

u32 r4_wrapper_0024bf20(u32 a0, u32 a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return r4_tgt_00331254(a1, a1, a2, a3);
}
