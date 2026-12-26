/* GT PSP EBOOT 0x0019b8f4 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_0016635c(u32 p0, u32 p1, u32 p2, void * p3, void * p4);
extern void r8u_call_001669c4(u32 p0, void * p1, void * p2, u32 p3, u32 p4);
extern u32 r8u_call_001993cc(void * p0);
extern void r8u_call_0019b764(void * p0, u32 p1);
extern void r8u_call_0019b82c(void * p0, u32 p1);
extern void r8u_call_001fcfa4(void * p0, u32 p1);
extern u32 r8u_call_00325034(float p0, float p1, void * p2);

void r8u_fn_0019b8f4(R8uV0019b8f4_0 * value, u32 value2)
{
    s32 tmp = 0;
    u32 tmp2 = 0;
    s32 tmp3 = 0;
    float tmp4 = 0;
    float tmp5 = 0;
    float tmp6 = 0;
    float ptr[4];

    r8u_call_001fcfa4(value, value2);
    tmp2 = value->f_13c;
    if ((tmp2 & 0x20) != 0) {
        value->f_13c = tmp2 & 0xffffffdf;
        r8u_call_0019b764(value,value2);
        tmp2 = value->f_13c;
    }
    if ((tmp2 & 0x40) == 0) {
        tmp3 = value->f_158;
    }  else {
        value->f_13c = tmp2 & 0xffffffbf;
        r8u_call_0019b82c(value,value2);
        tmp3 = value->f_158;
    }
    if ((tmp3 != 0) && (value->f_15c != 0)) {
        tmp = r8u_call_001993cc(value);
        if (tmp == 0) {
            r8u_call_0016635c(tmp3,0,0,0,ptr);
        }  else {
            r8u_call_0016635c(tmp3,0,0,ptr,0);
        }
        tmp6 = ptr[0];
        tmp3 = r8u_call_001993cc(value);
        if (tmp3 == 0) {
            r8u_call_0016635c(value->f_15c,0,0,0,ptr);
            tmp5 = ptr[0];
        }  else {
            r8u_call_0016635c(value->f_15c,0,0,ptr,0);
            tmp5 = ptr[0];
        }
        r8u_call_00325034(gt_fpu_from_bits(value->f_120),0.30000001192092896f,(void *)(((u8 *)value)+ 0x140));
        tmp4 = value->f_130 - value->f_12c;
        if (0.0f < tmp4) {
            tmp6 = ((value->f_148 - value->f_12c) / tmp4) * (tmp6 - tmp5);
            tmp3 = r8u_call_001993cc(value);
            ptr[0] = tmp6;
            if (tmp3 == 0) {
                r8u_call_001669c4(value->f_15c,0,ptr,0,0);
            }  else {
                r8u_call_001669c4(value->f_15c,ptr,0,0,0);
            }
        }
    }
    return;
}