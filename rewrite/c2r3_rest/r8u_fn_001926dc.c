/* GT PSP EBOOT 0x001926dc - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void * r8u_call_00161ce0(void * p0);
extern void r8u_call_00165b98(void * p0, void * p1, void * p2, void * p3, void * p4);
extern void r8u_call_0016635c(void * p0, void * p1, void * p2, void * p3, void * p4);

void r8u_fn_001926dc(R8uV001926dc_0 * value, void * value2, R8uV001926dc_1 * third, R8uV001926dc_1 * fourth)
{
    void * tmp = 0;
    void * tmp2 = 0;
    float tmp3 = 0;
    float tmp4 = 0;
    float tmp5 = 0;
    float tmp6 = 0;
    float tmp7 = 0;
    float tmp8 = 0;
    float tmp9 = 0;
    float ptr[3];
    float tmp10 = 0;
    float tmp11 = 0;
    float tmp12 = 0;
    float tmp13 = 0;
    float tmp14 = 0;
    float tmp15 = 0;
    float tmp16 = 0;
    float tmp17 = 0;

    if (value2 == 0) {
        return;
    }
    tmp10 = 0.0f;
    tmp13 = 0.0f;
    tmp11 = 0.0f;
    tmp12 = 0.0f;
    tmp = r8u_call_00161ce0(value2);
    if (tmp == GT_LOAD_P(void, value->f_130)) {
        r8u_call_0016635c(value2,&tmp10,&tmp11,&tmp12,&tmp13);
        tmp2 = GT_LOAD_P(void, value->f_130);
    }  else {
        r8u_call_00165b98(value2,&tmp10,&tmp11,&tmp12,&tmp13);
        r8u_call_00165b98(GT_LOAD_P(void, value->f_130),&tmp9,ptr,0,0);
        tmp10 = tmp10 - tmp9;
        tmp11 = tmp11 - ptr[0];
        tmp2 = GT_LOAD_P(void, value->f_130);
    }
    r8u_call_0016635c(tmp2,&tmp5,&tmp6,&tmp7,&tmp8);
    tmp16 = 0.0f;
    tmp17 = 0.0f;
    tmp15 = 0.0f;
    tmp14 = 0.0f;
    r8u_call_0016635c(value,0,0,&tmp16,&tmp17);
    if (tmp16 < tmp7) {
        if (((value->f_12c) & 1) == 0) {
            tmp10 = (tmp16 - tmp12) * 0.5f - tmp10;
            if (tmp10 <= tmp16 - tmp7) {
                tmp10 = tmp16 - tmp7;
            }
        }  else {
            if (tmp10 + tmp5 < 0.0f) {
                tmp3 = 0.0f;
            }  else {
                if (tmp10 + tmp5 <= tmp16 - tmp12) goto label_001928c0;
                tmp3 = 1.0f;
            }
            tmp10 = tmp3 * (tmp16 - tmp12) - tmp10;
            if (tmp10 <= tmp16 - tmp7) {
                tmp10 = tmp16 - tmp7;
            }
        }
        if (tmp10 < 0.0f) {
            third->f_0 = tmp10;
            goto label_001928c0;
        }
        tmp14 = 0.0f;
    }
    third->f_0 = tmp14;
    label_001928c0: if (tmp17 < tmp8) {
        if (((value->f_12c) & 2) == 0) {
            tmp3 = (tmp17 - tmp13) * 0.5f - tmp11;
            if (tmp3 <= tmp17 - tmp8) {
                tmp3 = tmp17 - tmp8;
            }
        }  else {
            if (tmp11 + tmp6 < 0.0f) {
                tmp4 = 0.0f;
            }  else {
                if (tmp11 + tmp6 <= tmp17 - tmp13) {
                    return;
                }
                tmp4 = 1.0f;
            }
            tmp3 = tmp17 - tmp8;
            tmp11 = tmp4 * (tmp17 - tmp13) - tmp11;
            if (tmp3 < tmp11) {
                tmp3 = tmp11;
            }
        }
        if (tmp3 < 0.0f) {
            fourth->f_0 = tmp3;
            return;
        }
        tmp15 = 0.0f;
    }
    fourth->f_0 = tmp15;
    return;
}