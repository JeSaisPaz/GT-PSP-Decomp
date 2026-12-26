/* GT PSP EBOOT 0x001956b8 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void * r8u_call_001912d8(u32 p0);

/* returns in $f0: lwc1 $f0,0x18(v0), and mtc1 zero,$f0 on both null paths */
float r8u_fn_001956b8(R8uV001956b8_1 * value)
{
    R8uV001956b8_0 * tmp = 0;
    float tmp2 = 0.0f;

    if (value->f_124 == 0) {
        tmp2 = 0.0f;
    }  else {
        tmp = r8u_call_001912d8(value->f_124);
        if (tmp == 0) {
            tmp2 = 0.0f;
        }  else {
            tmp = r8u_call_001912d8(value->f_124);
            tmp2 = tmp->f_18;
        }
    }
    return tmp2;
}