/* GT PSP EBOOT 0x001a3414 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_call_001a317c(void * p0);
extern void r8u_call_001a4978(u32 p0, u32 p1);
extern void r8u_call_003304e0(void * p0);
extern void r8u_call_0033057c(void * p0);
extern u8 r8u_data_004f0994[];

void r8u_fn_001a3414(R8uV001a3414_0 * value, u32 value2)
{
    s32 tmp = 0;
    s32 tmp2 = 0;

    tmp = r8u_call_001a317c(value);
    if (tmp == 0) {
        return;
    }
    r8u_call_003304e0(r8u_data_004f0994);
    tmp2 = value->f_18;
    if (tmp2 == 0) {
        tmp2 = value->f_1c;
        if (tmp2 == 0) {
            tmp2 = 1;
            value->f_1c = 1;
            if (GT_LOAD_P(R8uV001a3414_1, value->f_20) != 0) {
                r8u_vcfn_001a3414_1(GT_LOAD_P(void, GT_LOAD_P(R8uV001a3414_3, GT_LOAD_P(R8uV001a3414_1, value->f_20)->f_0)->f_1b0), GT_LOAD_P(R8uV001a3414_1, value->f_20));
                tmp2 = value->f_1c;
            }
        }
        if (tmp2 == 1) {
            if ((GT_LOAD_P(R8uV001a3414_1, value->f_20) == 0) || (((GT_LOAD_P(R8uV001a3414_1, value->f_20)->f_60) & 0x40000) == 0)) {
                tmp2 = 1;
                value->f_18 = 1;
                value->f_1c = 0;
            }  else {
                tmp2 = value->f_18;
            }
        }  else {
            tmp2 = value->f_18;
        }
    }  else if (tmp2 == 2) {
        tmp2 = value->f_1c;
        if (tmp2 == 0) {
            tmp2 = 1;
            value->f_1c = 1;
            if (GT_LOAD_P(R8uV001a3414_1, value->f_24) != 0) {
                r8u_vcfn_001a3414_2(GT_LOAD_P(void, GT_LOAD_P(R8uV001a3414_3, GT_LOAD_P(R8uV001a3414_1, value->f_24)->f_0)->f_1b0), GT_LOAD_P(R8uV001a3414_1, value->f_24));
                tmp2 = value->f_1c;
            }
        }
        if (tmp2 == 1) {
            if ((GT_LOAD_P(R8uV001a3414_1, value->f_24) == 0) || (((GT_LOAD_P(R8uV001a3414_1, value->f_24)->f_60) & 0x40000) == 0)) {
                tmp2 = 3;
                value->f_1c = 2;
                value->f_18 = 3;
            }  else {
                tmp2 = value->f_18;
            }
        }  else {
            tmp2 = value->f_18;
        }
    }
    value->f_38 = tmp2;
    if (tmp2 != 3) {
        r8u_call_001a4978(value2,tmp);
    }
    r8u_call_0033057c(r8u_data_004f0994);
    return;
}