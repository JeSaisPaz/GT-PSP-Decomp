/* GT PSP EBOOT 0x001859a8 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void * r8u_call_001601c4(void * p0, void * p1);

void r8u_fn_001859a8(R8uV001859a8_0 * value, R8uV001859a8_0 * value2)
{
    if (value2 != (void *)(((u8 *)value)+ 0x100)) {
        r8u_call_001601c4((void *)(((u8 *)value)+ 0x100), value2);
        value->f_110 = value2->f_10;
    }
    return;
}