/* GT PSP EBOOT 0x001929bc - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void r8u_call_001669c4(u32 p0, void * p1, void * p2, u32 p3, u32 p4);
extern void r8u_call_001926dc(void * p0, u32 p1, void * p2, void * p3);

void r8u_fn_001929bc(R8uV001929bc_0 * value, s32 value2)
{
    u32 tmp = 0;
    u32 tmp2 = 0;
    u32 tmp3 = 0;
    u32 tmp4 = 0;

    if (value2 != 0) {
        r8u_call_001926dc(value,value2,&tmp,&tmp2);
        tmp4 = tmp;
        tmp3 = tmp2;
        r8u_call_001669c4(value->f_130,&tmp4,&tmp3,0,0);
    }
    return;
}