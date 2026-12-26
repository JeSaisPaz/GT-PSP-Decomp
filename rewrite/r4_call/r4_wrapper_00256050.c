/* GT PSP EBOOT 0x00256050 - straight-line wrapper with 1 call(s). */
#include "r4_call.h"

void r4_tgt_00256000(u32 a0, u32 a1, void * a2, void * a3);

void r4_wrapper_00256050(void * a0, void * a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    r4_tgt_00256000(1, 0xffff, a2, a3);
    return;
}
