/* GT PSP EBOOT 0x0019ce24 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern float r8u_call_0019cb28(void * p0);
extern float r8u_call_0019cdb4(void * p0);
extern u32 r8u_call_001d65c0(void * p0, void * p1);
extern u32 r8u_call_0020b8c8(void * p0);

void r8u_fn_0019ce24(R8uV0019ce24_0 * value)
{
    s32 tmp = 0;
    u32 tmp2 = 0;
    u32 tmp3 = 0;
    R8uV0019ce24_4 * ptr = 0;
    u8 * ptr2 = 0;
    u8 * ptr3 = 0;
    float tmp4 = 0;
    float tmp5 = 0;
    float tmp6 = 0;
    float ptr4[4];

    if ((GT_LOAD_P(R8uV0019ce24_4, value->f_b4) != 0) && (tmp = r8u_call_001d65c0(value,ptr4), tmp != 0)) {
        tmp5 = (float)r8u_call_0019cdb4(value);
        tmp4 = 1.0f - ptr4[0];
        tmp6 = (float)r8u_call_0019cb28(value);
        tmp = value->f_7c;
        tmp4 = tmp5 * tmp4 + tmp6 * ptr4[0];
        if (tmp == 1) {
            ptr3 = GT_LOAD_P(void, GT_LOAD_P(R8uV0019ce24_5, GT_LOAD_P(R8uV0019ce24_4, value->f_b4)->f_0)->f_3c);
            tmp2 = r8u_call_0020b8c8(value);
            ptr = GT_LOAD_P(R8uV0019ce24_4, value->f_b4);
            ptr2 = GT_LOAD_P(void, GT_LOAD_P(R8uV0019ce24_5, ptr->f_0)->f_38);
            tmp3 = r8u_call_0020b8c8(value);
            tmp5 = (float)r8u_vcfn_0019ce24_1(ptr2, ptr, tmp3);
            r8u_vcfn_0019ce24_2(ptr3, tmp4 + tmp5, ptr, tmp2);
        }  else if (tmp == 2) {
            ptr3 = GT_LOAD_P(void, GT_LOAD_P(R8uV0019ce24_5, GT_LOAD_P(R8uV0019ce24_4, value->f_b4)->f_0)->f_3c);
            tmp2 = r8u_call_0020b8c8(value);
            ptr = GT_LOAD_P(R8uV0019ce24_4, value->f_b4);
            ptr2 = GT_LOAD_P(void, GT_LOAD_P(R8uV0019ce24_5, ptr->f_0)->f_38);
            tmp3 = r8u_call_0020b8c8(value);
            tmp5 = (float)r8u_vcfn_0019ce24_3(ptr2, ptr, tmp3);
            r8u_vcfn_0019ce24_4(ptr3, tmp4 * tmp5, ptr, tmp2);
        }  else if (tmp == 0) {
            ptr = GT_LOAD_P(R8uV0019ce24_4, value->f_b4);
            ptr2 = GT_LOAD_P(void, GT_LOAD_P(R8uV0019ce24_5, ptr->f_0)->f_3c);
            tmp2 = r8u_call_0020b8c8(value);
            r8u_vcfn_0019ce24_5(ptr2, tmp4, ptr, tmp2);
        }
    }
    return;
}