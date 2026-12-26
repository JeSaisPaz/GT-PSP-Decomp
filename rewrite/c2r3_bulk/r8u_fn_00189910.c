/* GT PSP EBOOT 0x00189910 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern u32 r8u_call_00189854(void * p0, u32 p1);
extern u32 r8u_call_001898a0(void * p0, u32 p1);

u32 r8u_fn_00189910(R8uV00189910_0 * value, u32 value2, R8uV00189910_1 * value3)
{
    s32 tmp = 0;
    u32 tmp2 = 0;

    (void)value2;

    tmp = value3->f_28;
    if ((tmp == 0xff52) || (tmp == 0xff97)) {
        r8u_call_00189854(value,1);
        tmp2 = 2;
    }  else if ((tmp == 0xff54) || (tmp == 0xff99)) {
        r8u_call_001898a0(value,1);
        tmp2 = 2;
    }  else if (tmp == 0xff55) {
        r8u_call_00189854(value,0x10);
        tmp2 = 2;
    }  else if (tmp == 0xff56) {
        r8u_call_001898a0(value,0x10);
        tmp2 = 2;
    }  else {
        tmp2 = 0;
        if ((tmp == 0xff1b) && (tmp2 = 2, value->f_4c0 != '\0')) {
            value->f_4bc = 0;
            value->f_4c0 = 0;
        }
    }
    return tmp2;
}