/* GT PSP EBOOT 0x00199540 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern u32 r8u_call_0016afac(void * p0, u32 p1, void * p2);
extern void r8u_call_00199108(float p0, void * p1);
extern u32 r8u_call_001993d8(void * p0, u32 p1);
extern u32 r8u_call_0019948c(void * p0, u32 p1);

u32 r8u_fn_00199540(R8uV00199540_0 * value, u32 value2, R8uV00199540_1 * value3)
{
    s32 tmp = 0;
    u32 tmp2 = 0;

    tmp2 = value3->f_28;
    tmp = r8u_call_001993d8(value,tmp2);
    if ((tmp != 0) || (tmp = r8u_call_0019948c(value,tmp2), tmp != 0)) {
        r8u_call_00199108(value->f_120,value);
    }
    return r8u_call_0016afac(value,value2,value3);
}