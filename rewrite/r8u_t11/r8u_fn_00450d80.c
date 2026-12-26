/* GT PSP EBOOT 0x00450d80 - translated from EBOOT decompilation */
#include "r8u_t11.h"

extern void r8u_call_00450cfc(void * p0, u32 p1);

void r8u_fn_00450d80(R8uV00450d80_0 * value, u32 value2)
{
    r8u_call_00450cfc(value,value->f_14 | value2);
    return;
}