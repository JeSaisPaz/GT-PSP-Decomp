/* GT PSP EBOOT 0x00196048 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001647d8(void * p0, u32 p1);
extern void r8u_call_0016635c(void * p0, void * p1, void * p2, void * p3, void * p4);
extern void r8u_call_001669c4(void * p0, void * p1, void * p2, void * p3, void * p4);
extern u32 r8u_call_001912d8(void * p0);
extern void r8u_call_001f7c08(void * p0, u32 p1);

void r8u_fn_00196048(R8uV00196048_3 * value, u32 value2)
{
    R8uV00196048_0 * tmp = 0;
    R8uV00196048_1 * tmp2 = 0;
    R8uV00196048_2 * tmp3 = 0;
    float tmp4 = 0;
    float tmp5 = 0;
    float tmp6 = 0;
    float tmp7 = 0;
    float ptr[4];
    s32 tmp8 = 0;

    if ((GT_LOAD_P(R8uV00196048_1, value->f_124) != 0) && (tmp = gt_ptr_from_u32(r8u_call_001912d8(GT_LOAD_P(R8uV00196048_1, value->f_124))), tmp != 0)) {
        if (GT_LOAD_P(void, value->f_130) == 0) {
            tmp2 = GT_LOAD_P(R8uV00196048_1, value->f_134);
        }  else {
            r8u_call_001647d8(GT_LOAD_P(void, value->f_130),tmp->f_1d);
            tmp2 = GT_LOAD_P(R8uV00196048_1, value->f_134);
        }
        if (tmp2 == 0) {
            tmp2 = GT_LOAD_P(R8uV00196048_1, value->f_124);
        }  else {
            r8u_call_001647d8(tmp2,tmp->f_1c);
            tmp2 = GT_LOAD_P(R8uV00196048_1, value->f_124);
        }
        tmp3 = GT_LOAD_P(R8uV00196048_2, value->f_128);
        tmp7 = tmp->f_18;
        tmp4 = tmp->f_14;
        tmp8 = (s32) gt_u32_from_ptr(GT_LOAD_P(R8uV00196048_0, tmp2->f_120));
        if (tmp3 == 0) {
            tmp3 = (R8uV00196048_2 *)GT_LOAD_P(R8uV00196048_1, value->f_12c);
            if (tmp8 == 1) {
                r8u_call_0016635c(tmp2,0,ptr,0,0);
                tmp6 = ptr[0];
                r8u_call_0016635c(GT_LOAD_P(R8uV00196048_1, value->f_124),0,0,0,ptr);
            }  else {
                r8u_call_0016635c(tmp2,ptr,0,0,0);
                tmp6 = ptr[0];
                r8u_call_0016635c(GT_LOAD_P(R8uV00196048_1, value->f_124),0,0,ptr,0);
            }
        }  else if (tmp8 == 1) {
            r8u_call_0016635c(tmp3,0,0,0,ptr);
            tmp6 = 0.0f;
        }  else {
            r8u_call_0016635c(tmp3,0,0,ptr,0);
            tmp6 = 0.0f;
        }
        tmp2 = GT_LOAD_P(R8uV00196048_1, value->f_12c);
        if (tmp2 != 0) {
            tmp5 = ptr[0] * tmp7;
            tmp6 = tmp6 + ptr[0] * tmp4;
            if (tmp8 == 0) {
                ptr[0] = tmp6;
                r8u_call_001669c4(tmp2,ptr,0,0,0);
                ptr[0] = tmp5;
                r8u_call_001669c4(GT_LOAD_P(R8uV00196048_1, value->f_12c),0,0,ptr,0);
            }  else if (tmp8 == 1) {
                ptr[0] = tmp6;
                r8u_call_001669c4(tmp2,0,ptr,0,0);
                ptr[0] = tmp5;
                r8u_call_001669c4(GT_LOAD_P(R8uV00196048_1, value->f_12c),0,0,0,ptr);
            }
        }
        if (tmp3 != 0) {
            if (value->f_120 == 1) {
                tmp3->f_e0 =(( tmp3->f_e0) & 0xffffbfff)| (u32)(tmp7 < 1.0f) << 0xe;
            }  else {
                tmp3->f_e0 =(( tmp3->f_e0) & 0xffffbfff)| (u32)(value->f_120 == 0) << 0xe;
            }
        }
    }
    r8u_call_001f7c08(value,value2);
    return;
}