/* GT PSP EBOOT 0x0018e320 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_00162b20(u32 p0, void * p1, void * p2, void * p3, void * p4);
extern u32 r8u_call_001630a0(u32 p0);
extern u32 r8u_call_001633f4(void * p0);
extern u32 r8u_call_00164a38(u32 p0);
extern void r8u_call_0016635c(void * p0, u32 p1, u32 p2, void * p3, void * p4);
extern void r8u_call_001677ac(u32 p0, void * p1, void * p2);
extern u32 r8u_call_001fc448(void * p0, u32 p1);
extern void r8u_call_001fdc30(void * p0, u32 p1);
extern void r8u_call_00209048(void * p0, void * p1, void * p2, void * p3, void * p4);
extern void r8u_call_00212ea4(void * p0);
extern void r8u_call_00213414(float p0, float p1, float p2, float p3, void * p4, u32 p5);

void r8u_fn_0018e320(R8uV0018e320_0 * value, u32 value2)
{
    s32 tmp = 0;
    s32 tmp2 = 0;
    float tmp3 = 0;
    float tmp4 = 0;
    float tmp5 = 0;
    float tmp6 = 0;
    float tmp7 = 0;
    float tmp8 = 0;
    float tmp9 = 0;
    float tmp10 = 0;
    float tmp11 = 0;
    float tmp12 = 0;
    float tmp13 = 0;
    float tmp14 = 0;
    float tmp15 = 0;
    float tmp16 = 0;
    s32 tmp17 = 0;
    s32 tmp18 = 0;
    s32 tmp19 = 0;
    s32 tmp20 = 0;
    float tmp21 = 0;
    float tmp22 = 0;
    u8 ptr[16];

    tmp = r8u_call_001633f4(value);
    if (tmp != 0) {
        r8u_call_00209048(value,&tmp17,&tmp18,&tmp19,&tmp20);
        r8u_call_0016635c(value,0,0,&tmp15,&tmp16);
        tmp12 = tmp15 - (float)tmp18;
        tmp9 = tmp16 - (float)tmp20;
        tmp10 = (float)tmp17;
        tmp7 = (float)tmp19;
        if ((value->f_124 == 0) || (tmp = r8u_call_001fc448(value, value->f_124), tmp == 0)) {
            tmp11 = 0.0f;
            tmp13 = tmp11;
        }  else {
            r8u_call_001677ac(value->f_124,&tmp21,&tmp22);
            r8u_call_00162b20(value->f_124,0,0,&tmp19,&tmp20);
            tmp22 = (float)(tmp19 + tmp20) + tmp22;
            tmp = r8u_call_001630a0(value->f_124);
            if (tmp == 3) {
                tmp11 = value->f_138 + tmp22;
                tmp13 = 0.0f;
            }  else {
                tmp11 = 0.0f;
                tmp13 = value->f_138 + tmp22;
            }
        }
        if ((value->f_128 == 0) || (tmp = r8u_call_001fc448(value, value->f_128), tmp == 0)) {
            tmp8 = 0.0f;
            tmp14 = tmp8;
        }  else {
            r8u_call_001677ac(value->f_128,&tmp21,&tmp22);
            r8u_call_00162b20(value->f_128,&tmp17,&tmp18,0,0);
            tmp21 = (float)(tmp17 + tmp18) + tmp21;
            tmp = r8u_call_001630a0(value->f_128);
            if (tmp == 2) {
                tmp8 = value->f_134 + tmp21;
                tmp14 = 0.0f;
            }  else {
                tmp8 = 0.0f;
                tmp14 = value->f_134 + tmp21;
            }
        }
        r8u_call_00212ea4(ptr);
        for (tmp = value->f_f4;
        tmp != 0;
        tmp = r8u_call_00164a38(tmp)) {
            tmp2 = r8u_call_001fc448(value,tmp);
            if (tmp2 != 0) {
                tmp3 = tmp12 - tmp8;
                tmp4 = tmp14 + tmp10;
                tmp5 = tmp9 - tmp11;
                tmp6 = tmp13 + tmp7;
                if (tmp != value->f_120) {
                    tmp3 = tmp12 - tmp8;
                    tmp4 = tmp14 + tmp10;
                    tmp5 = tmp9;
                    tmp6 = tmp7;
                    if (tmp != value->f_124) {
                        tmp3 = tmp12;
                        tmp4 = tmp10;
                        tmp5 = tmp9 - tmp11;
                        tmp6 = tmp13 + tmp7;
                        if (tmp != value->f_128) {
                            tmp5 = tmp9;
                            tmp6 = tmp7;
                        }
                    }
                }
                r8u_call_00213414(tmp4,tmp3,tmp6,tmp5,ptr,tmp);
            }
        }
    }
    r8u_call_001fdc30(value,value2);
    return;
}