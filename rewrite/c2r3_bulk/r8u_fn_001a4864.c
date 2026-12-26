/* GT PSP EBOOT 0x001a4864 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void r8u_call_00257ad8(void * p0, u32 p1);

void r8u_fn_001a4864(void * value, R8uV001a4864_0 * other)
{
    if ((void *)((void *)(((u8 *)value)+ 0x28)) == other) {
        return;
    }
    r8u_call_00257ad8((void *)((void *)(((u8 *)value)+ 0x28)),other->f_0);
    return;
}