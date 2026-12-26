/* GT PSP EBOOT 0x001a50b4 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_00346c54(void * p0, u32 p1, u32 p2);
extern void * r8u_call_0036061c(u32 p0);
extern void r8u_call_00360654(void * p0);
extern u32 r8u_scalar_00488c10;

void r8u_fn_001a50b4(R8uV001a50b4_1 * self, s32 value2, s32 value3, u32 value4)
{
    int tmp = 0;
    R8uV001a50b4_0 * tmp2 = 0;
    R8uV001a50b4_0 * tmp3 = 0;
    void * tmp4 = 0;
    s32 tmp5 = 0;
    s32 tmp6 = 0;

    (void)tmp4;

    tmp2 = r8u_call_0036061c(value3 << 3);
    if (value3 != 0) {
        tmp5 = 1;
        do {
            tmp = tmp5 != value3;
            tmp5 = tmp5 + 1;
        }  while (tmp);
    }
    if (value3 < 1) {
        tmp3 = GT_LOAD_P(R8uV001a50b4_0, self->f_0);
    }  else {
        tmp6 = 0;
        tmp3 = tmp2;
        do {
            tmp6 = tmp6 + 1;
            r8u_call_00346c54(tmp3,value2,value4);
            tmp5 = tmp5 + 8;
            value2 = value2 + 8;
        }  while (value3 != tmp6);
        tmp3 = GT_LOAD_P(R8uV001a50b4_0, self->f_0);
    }
    r8u_vcfn_001a50b4_1(GT_LOAD_P(void, tmp3->f_10c), self, r8u_scalar_00488c10, value3, tmp2, 0, 0);
    if (tmp2 == 0) {
        return;
    }
    r8u_call_00360654(tmp2);
    return;
}