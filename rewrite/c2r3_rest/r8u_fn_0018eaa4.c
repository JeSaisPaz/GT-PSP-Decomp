/* GT PSP EBOOT 0x0018eaa4 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_00162b20(u32 p0, void * p1, void * p2, void * p3, void * p4);
extern void r8u_call_00162cf0(float p0, float p1, void * p2);
extern void r8u_call_0016326c(u32 p0, void * p1, void * p2);
extern u32 r8u_call_00164a38(u32 p0);
extern u32 r8u_call_00164de4(void * p0);
extern void r8u_call_001677ac(u32 p0, void * p1, void * p2);
extern u32 r8u_call_001fc448(void * p0, u32 p1);
extern void r8u_call_001fcab0(void *, u32);
extern void r8u_call_00209048(void * p0, void * p1, void * p2, void * p3, void * p4);

void r8u_fn_0018eaa4(R8uV0018eaa4_0 * value, u32 value2)
{
    s32 tmp = 0;
    s32 tmp2 = 0;
    float tmp3 = 0;
    float tmp4 = 0;
    float tmp5 = 0;
    u8 tmp6 = 0;
    u8 ptr[3];
    float tmp7 = 0;
    float tmp8 = 0;
    s32 tmp9 = 0;
    s32 tmp10 = 0;
    s32 tmp11 = 0;
    s32 tmp12 = 0;
    float tmp13 = 0;
    float tmp14 = 0;
    float tmp15 = 0;
    float tmp16 = 0;
    float tmp17 = 0;
    float ptr2[4];

    r8u_call_001fcab0(value, value2);
    tmp = r8u_call_00164de4(value);
    tmp5 = 0.0f;
    if (tmp == 0) {
        return;
    }
    tmp4 = 0.0f;
    for (tmp = value->f_f4;
    tmp != 0;
    tmp = r8u_call_00164a38(tmp)) {
        if (((tmp != value->f_120) && (tmp != value->f_124)) && (tmp != value->f_128)) {
            tmp2 = r8u_call_001fc448(value,tmp);
            if (tmp2 != 0) {
                r8u_call_001677ac(tmp,&tmp7,&tmp8);
                r8u_call_00162b20(tmp,&tmp9,&tmp10,&tmp11,&tmp12);
                tmp8 = (float)(tmp11 + tmp12) + tmp8;
                tmp7 = (float)(tmp9 + tmp10) + tmp7;
                r8u_call_0016326c(tmp,&tmp6,ptr);
                if (tmp4 < tmp7) {
                    tmp4 = tmp7;
                }
                if (tmp5 < tmp8) {
                    tmp5 = tmp8;
                }
            }
        }
    }
    tmp13 = 0.0f;
    tmp14 = 0.0f;
    if (value->f_120 != 0) {
        tmp = r8u_call_001fc448(value, value->f_120);
        if (tmp == 0) {
            tmp = value->f_124;
            goto label_0018ec58;
        }
        r8u_call_001677ac(value->f_120,&tmp13,&tmp14);
        r8u_call_00162b20(value->f_120,&tmp9,&tmp10,&tmp11,&tmp12);
        tmp13 = (float)(tmp9 + tmp10) + tmp13;
        tmp14 = (float)(tmp11 + tmp12) + tmp14;
    }
    tmp = value->f_124;
    label_0018ec58: tmp15 = 0.0f;
    tmp16 = 0.0f;
    if ((tmp != 0) && (tmp = r8u_call_001fc448(value, value->f_124), tmp != 0)) {
        r8u_call_001677ac(value->f_124,&tmp15,&tmp16);
        r8u_call_00162b20(value->f_124,&tmp9,&tmp10,&tmp11,&tmp12);
        tmp15 = (float)(tmp9 + tmp10) + tmp15;
        tmp16 = (float)(tmp11 + tmp12) + tmp16;
    }
    tmp17 = 0.0f;
    ptr2[0] = 0.0f;
    if ((value->f_128 != 0) && (tmp = r8u_call_001fc448(value, value->f_128), tmp != 0)) {
        r8u_call_001677ac(value->f_128,&tmp17,ptr2);
        r8u_call_00162b20(value->f_128,&tmp9,&tmp10,&tmp11,&tmp12);
        tmp17 = (float)(tmp9 + tmp10) + tmp17;
        ptr2[0] = (float)(tmp11 + tmp12) + ptr2[0];
    }
    tmp7 = tmp15;
    if (tmp15 <= tmp13) {
        tmp7 = tmp13;
    }
    tmp8 = ptr2[0];
    if (ptr2[0] <= tmp14) {
        tmp8 = tmp14;
    }
    tmp7 = tmp7 + value->f_134 + tmp17;
    tmp8 = tmp8 + value->f_138 + tmp16;
    tmp3 = tmp7;
    if (tmp7 <= tmp4) {
        tmp3 = tmp4;
    }
    tmp4 = tmp8;
    if (tmp8 <= tmp5) {
        tmp4 = tmp5;
    }
    if ((0.0f < tmp3) || (0.0f < tmp4)) {
        r8u_call_00209048(value,&tmp9,&tmp10,&tmp11,&tmp12);
        r8u_call_00162cf0(tmp3 + (float)(tmp9 + tmp10),tmp4 + (float)(tmp11 + tmp12),value);
    }
    return;
}