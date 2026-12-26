/* GT PSP EBOOT 0x00191db0 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_0016635c(void * p0, void * p1, void * p2, void * p3, void * p4);
extern void r8u_call_001677ac(void * p0, void * p1, void * p2);
extern u32 r8u_call_00190810(void * p0);
extern u32 r8u_call_001908a8(void * p0);
extern void r8u_call_001fcc58(void * p0, u32 p1);
extern void r8u_call_0020a918(float p0, float p1, float p2, float p3, u32 p4);

void r8u_fn_00191db0(R8uV00191db0_0 * value, u32 value2)
{
    s32 tmp = 0;
    float tmp2 = 0;
    float tmp3 = 0;
    float tmp4 = 0;
    float tmp5 = 0;
    float tmp6 = 0;
    float ptr[3];

    if (GT_LOAD_P(void, value->f_130) != 0) {
        r8u_call_0016635c(value,0,0,&tmp2,&tmp3);
        r8u_call_0016635c(GT_LOAD_P(void, value->f_130),&tmp4,&tmp5,0,0);
        r8u_call_001677ac(GT_LOAD_P(void, value->f_130),&tmp6,ptr);
        tmp = r8u_call_00190810(value);
        if (tmp != 0) {
            r8u_call_0020a918(-tmp4,tmp2,tmp6,gt_fpu_from_bits(value->f_13c),tmp);
        }
        tmp = r8u_call_001908a8(value);
        if (tmp != 0) {
            r8u_call_0020a918(-tmp5,tmp3,ptr[0],gt_fpu_from_bits(value->f_140),tmp);
        }
        value->f_144 = tmp2 - tmp6;
        value->f_148 = tmp3 - ptr[0];
    }
    r8u_call_001fcc58(value,value2);
    return;
}