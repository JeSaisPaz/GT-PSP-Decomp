/* GT PSP EBOOT 0x00450d44 - translated from EBOOT decompilation */
#include "r8u_t11.h"

extern void r8u_call_00450cfc(void * p0, u32 p1);

u32 r8u_fn_00450d44(R8uV00450d44_0 * value, u32 value2)
{
    u32 tmp;

    tmp = value->f_78;
    value->f_78 = value2;
    r8u_call_00450cfc(value,0);
    return tmp;
}