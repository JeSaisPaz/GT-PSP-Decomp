/* GT PSP EBOOT 0x001a49a0 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_00164ccc(void * p0, void * p1);
extern u32 r8u_call_001a4988(void * p0);
extern void r8u_call_001a4990(void * p0, u32 p1);
extern void r8u_call_001a4998(void * p0, u32 p1);

void r8u_fn_001a49a0(R8uV001a49a0_0 * value, R8uV001a49a0_1 * value2)
{
    u32 tmp = 0;

    value->f_138 = 1;
    value->f_118 = 0;
    value->f_11c = 0;
    value->f_13c = 0;
    value->f_140 = 0;
    value->f_144 = 0;
    value->f_14c = 0;
    value->f_148 = 0;
    tmp = r8u_call_001a4988(value);
    if ((((value2->f_e0) & 0x8000) != 0) || (((value2->f_e4) & 0x40) != 0)) {
        r8u_call_001a4990(value,0);
        r8u_call_001a4998(value,1);
        r8u_call_00164ccc(value2,value);
    }
    r8u_call_001a4990(value,tmp);
    r8u_call_001a4998(value,2);
    r8u_call_00164ccc(value2,value);
    return;
}