/* GT PSP EBOOT 0x0043a010 - translated from EBOOT decompilation */
#include "r8u_t04.h"

extern u32 r8u_call_0035e344(u32 p0);
extern void r8u_call_00380e84(u32 p0, u32 p1, u32 p2);

u32 r8u_fn_0043a010(R8uV0043a010_0 * value)
{
    u32 tmp;
    u32 tmp2;

    tmp2 = value->f_c;
    tmp = r8u_call_0035e344(0x14);
    r8u_call_00380e84(tmp,tmp2,value->f_18);
    return tmp;
}