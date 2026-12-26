/* GT PSP EBOOT 0x0024cfc0 - straight-line wrapper with 1 call(s). */
#include "r4_call.h"

void r4_tgt_0024cf70(u32 a0, u32 a1, void * a2, void * a3);

void r4_wrapper_0024cfc0(void * a0, void * a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    r4_tgt_0024cf70(0, 0xffff, a2, a3);
    return;
}
