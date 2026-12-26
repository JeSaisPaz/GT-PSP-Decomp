/* GT PSP EBOOT 0x00193d38 - translated from EBOOT decompilation */
#include "c2r3_rest.h"
#include "../include/gt_fpu.h"

extern u32 r8u_call_00165330(void * p0);
extern void r8u_call_00165b98(void * p0, void * p1, void * p2, void * p3, void * p4);
extern void r8u_call_0016635c(u32 p0, void * p1, void * p2, void * p3, void * p4);
extern void r8u_call_001669c4(u32 p0, void * p1, void * p2, u32 p3, u32 p4);
extern void r8u_call_0017383c(u32 p0, void * p1);
extern float r8u_call_00191cb0(void * p0);
extern float r8u_call_00192308(void * p0);
extern void * r8u_call_00192a18(float p0, void * p1, void * p2);
extern u32 r8u_call_00193c1c(void * p0, void * p1, void * p2);
extern void r8u_call_0019897c(void * p0, void * p1, void * p2, void * p3, void * p4);
extern u32 r8u_call_001a6910(void * p0);
extern void r8u_call_001a695c(void * p0, void * p1, void * p2);
extern void r8u_call_001a69bc(float p0, float p1, void * p2);
extern u32 r8u_call_001a6c8c(void * p0);
extern u32 r8u_call_001b94dc(void * p0);
extern void r8u_call_001d47e0(float p0, void * p1, u32, u32);
extern void r8u_call_001fcfa4(void * p0, void * p1);
extern void r8u_call_0020b0cc(void * p0, u32, float);
extern void r8u_call_00257930(u32 p0);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257b7c(void * p0);
extern void r8u_call_00294a70(void * p0);
extern void r8u_call_003304e0(void * p0);
extern void r8u_call_0033057c(void * p0);
extern u8 r8u_data_004a03f8[];
extern u8 r8u_data_004f0598[];

void r8u_fn_00193d38(R8uV00193d38_1 * value, R8uV00193d38_3 * value2)
{
    u32 tmp = 0;
    R8uV00193d38_0 * tmp2 = 0;
    void * tmp3 = 0;
    u32 tmp4 = 0;
    u32 tmp5 = 0;
    void * tmp6 = 0;
    s32 tmp7 = 0;
    s32 tmp8 = 0;
    float tmp9 = 0;
    float tmp10 = 0;
    float tmp11 = 0;
    float tmp12 = 0;
    float tmp13 = 0;
    u8 ptr[4];
    float tmp14 = 0;
    float tmp15 = 0;
    float tmp16 = 0;
    float tmp17 = 0;
    float tmp18 = 0;
    float tmp19 = 0;
    float tmp20 = 0;
    float tmp21 = 0;
    float tmp22 = 0;
    float tmp23 = 0;
    float tmp24 = 0;
    float tmp25[2];
    s32 tmp27 = 0;
    s32 tmp28 = 0;
    s32 tmp29 = 0;

    r8u_call_001fcfa4(value, value2);
    if ((value2 != 0) && (value->f_130 != 0)) {
        tmp6 = GT_LOAD_P(void, value->f_120);
        tmp29 = r8u_ptr_word(tmp6);
        tmp27 = r8u_call_001b94dc(value);
        if (((tmp27 == 0) || ((tmp28 = r8u_call_001a6910(value2), tmp28 == 0 || (((((R8uV00193d38_0 *) gt_ptr_from_u32(tmp27))->f_138) & 0x80) == 0)))) && (tmp29 != 1)) {
            if (tmp6 == 0) {
                tmp27 = r8u_call_00193c1c(value,(void *)(((u8 *)value)+ 0x134),(void *)(((u8 *)value)+ 0x138));
                if (tmp27 != 0) {
                    r8u_call_0016635c(value->f_130,&tmp19,&tmp20,0,0);
                    tmp22 = value->f_134;
                    tmp11 = value->f_124 * (tmp22 - tmp19);
                    if ((tmp11 < -0.01f) || (0.01f < tmp11)) {
                        tmp22 = tmp19 + tmp11;
                        tmp21 = value->f_138;
                    }  else {
                        tmp21 = value->f_138;
                    }
                    tmp11 = value->f_124 * (tmp21 - tmp20);
                    if (-0.01f <= tmp11) {
                        if (0.01f < tmp11) {
                            tmp21 = tmp20 + tmp11;
                        }
                    }  else {
                        tmp21 = tmp20 + tmp11;
                    }
                    if (tmp22 == tmp19) {
                        if (tmp21 == tmp20) {
                            tmp27 = r8u_call_00165330(value);
                            if (tmp27 != 0) {
                                return;
                            }
                            if (value->f_154 == 0) {
                                value->f_154 = 0;
                                return;
                            }
                            r8u_call_00257930(value->f_154);
                            value->f_154 = 0;
                            return;
                        }
                        tmp4 = value->f_130;
                    }  else {
                        tmp4 = value->f_130;
                    }
                    r8u_call_001669c4(tmp4,&tmp22,&tmp21,0,0);
                }
            }  else if (tmp29 == 2) {
                r8u_call_0016635c(value->f_130,&tmp22,&tmp21,0,0);
                tmp19 = value->f_134;
                tmp11 = value->f_124 * (tmp19 - tmp22);
                if ((tmp11 < -0.01f) || (0.01f < tmp11)) {
                    tmp19 = tmp22 + tmp11;
                    tmp20 = value->f_138;
                }  else {
                    tmp20 = value->f_138;
                }
                tmp11 = value->f_124 * (tmp20 - tmp21);
                if ((tmp11 < -0.01f) || (0.01f < tmp11)) {
                    tmp20 = tmp21 + tmp11;
                    tmp4 = value->f_130;
                }  else {
                    tmp4 = value->f_130;
                }
                tmp21 = tmp20;
                tmp22 = tmp19;
                r8u_call_001669c4(tmp4,&tmp19,&tmp20,0,0);
            }  else if (tmp29 == 3) {
                r8u_call_00165b98(value,&tmp19,&tmp20,&tmp21,&tmp22);
                r8u_call_003304e0(r8u_data_004f0598);
                tmp5 = value->f_12c;
                if ((tmp5 & 0x18) == 0) {
                    tmp2 = (R8uV00193d38_0 *)GT_LOAD_P(R8uV00193d38_2, value->f_184);
                    tmp = ((((s32)(tmp5 << 0x1d) >> 0x1f) + 1U) & 1) * 4;
                    value->f_178 = 0;
                    value->f_12c =(tmp5 & 0xffffffe3)| tmp | 8;
                    if (tmp2 != 0) {
                        if (0.0f < value->f_128) {
                            r8u_call_001d47e0((*(float *)(void *)((u8 *)(value) + ((tmp) + (0x170))) / value->f_128) * value->f_188,tmp2, 0, 0);
                            tmp2 = (R8uV00193d38_0 *)GT_LOAD_P(R8uV00193d38_2, value->f_184);
                        }
                        if (tmp2 == 0) {
                            r8u_call_00257b7c(r8u_data_004a03f8);
                        }
                        r8u_call_0020b0cc(tmp2, 0, 0.0f);
                    }
                }  else if ((tmp5 & 0x18) == 8) {
                    if (GT_LOAD_P(R8uV00193d38_2, value->f_184) == 0) {
                        tmp11 = *(float *)(void *)((u8 *)(value) + (((tmp5 & 4)) + (0x170)));
                        if (0.0f < tmp11) {
                            tmp11 = gt_fpu_from_bits(value->f_178) + value->f_128 / tmp11;
                            value->f_178 = gt_fpu_bits(tmp11);
                        }  else {
                            tmp11 = 1.0f;
                            value->f_178 = 0x3f800000;
                        }
                        if (1.0f <= tmp11) {
                            tmp5 =(tmp5 & 0xffffffe7)| 0x10;
                            value->f_178 = 0x3f800000;
                            value->f_12c = tmp5;
                        }
                    }  else if (((GT_LOAD_P(R8uV00193d38_2, value->f_184)->f_60) & 0x40000) == 0) {
                        tmp5 =(tmp5 & 0xffffffe7)| 0x10;
                        value->f_178 = 0x3f800000;
                        value->f_12c = tmp5;
                    }
                    if (((tmp5 & 0x18) == 0x10) && (value->f_180 != 0)) {
                        r8u_call_00294a70(ptr);
                        r8u_call_0019897c(tmp25,value2,value,(void *)(((u8 *)value)+ 0x180),ptr);
                        r8u_call_002579ec(ptr);
                        r8u_call_0017383c(value2->f_14,tmp25);
                        r8u_call_002579ec(tmp25);
                    }
                }
                r8u_call_0033057c(r8u_data_004f0598);
                tmp2 = (void *)(((u8 *)value)+ (((value->f_12c) << 0x1d) >> 0x1f) * -0xc + 0x150);
                if (GT_LOAD_P(void, tmp2->f_8) != GT_LOAD_P(void, tmp2->f_c)) {
                    tmp9 = (float)r8u_call_00192308(value);
                    tmp29 = ((value->f_12c) << 0x1d) >> 0x1f;
                    tmp2 = (void *)(((u8 *)value)+ tmp29 * -0xc + 0x150);
                    tmp3 = GT_LOAD_P(void, tmp2->f_8);
                    tmp27 = (s32)((((s32) ((u32) (((s32) ((u8 *)GT_LOAD_P(void, tmp2->f_c) - (u8 *)tmp3)) >> 2) * 0x38e38e39u))));
                    tmp9 = tmp9 * *(float *)(void *)((u8 *)(value) + ((tmp29 * -4) + (0x170)));
                    tmp6 = tmp3;
                    tmp11 = 0.0f;
                    if (tmp27 != 1) {
                        tmp8 = 0;
                        tmp7 = 0;
                        do {
                            tmp6 = (void *)(((u8 *)tmp3)+ tmp7);
                            tmp10 = (float)r8u_call_00191cb0(tmp6);
                            tmp10 = tmp11 + tmp10;
                            tmp8 = tmp8 + 1;
                            tmp7 = tmp7 + 0x24;
                            if (tmp9 < tmp10) goto label_001944b8;
                            tmp11 = tmp10;
                        }  while (tmp27 + -1 != tmp8);
                        tmp6 = (void *)(((u8 *)tmp3)+ tmp8 * 0x24);
                    }
                    label_001944b8: tmp10 = (float)r8u_call_00191cb0(tmp6);
                    r8u_call_00192a18((tmp9 - tmp11) / tmp10,tmp25,tmp6);
                    tmp24 = -(tmp25[0] + tmp21 * -0.5f);
                    tmp23 = -(tmp25[1] + tmp22 * -0.5f);
                    value->f_134 = tmp24;
                    value->f_138 = tmp23;
                    r8u_call_001669c4(value->f_130,&tmp24,&tmp23,0,0);
                }
            }
        }  else {
            tmp27 = r8u_call_001a6c8c(value2);
            tmp29 = r8u_call_001b94dc(value);
            if (tmp27 == tmp29) {
                r8u_call_001a695c(value2,&tmp14,&tmp15);
                r8u_call_00165b98(value,&tmp16,&tmp17,&tmp18,&tmp24);
                tmp11 = tmp18 * 0.375f + tmp16;
                tmp13 = tmp18 * 0.25f;
                tmp12 = tmp24 * 0.25f;
                tmp10 = tmp24 * 0.375f + tmp17;
                r8u_call_0016635c(value->f_130,&tmp23,&tmp22,&tmp21,&tmp20);
                tmp9 = 0.0f;
                if (tmp14 < tmp11) {
                    tmp9 = tmp14 - tmp11;
                }
                tmp11 = tmp11 + tmp13;
                if (tmp11 < tmp14) {
                    tmp9 = tmp14 - tmp11;
                }
                tmp11 = 0.0f;
                if (tmp15 < tmp10) {
                    tmp11 = tmp15 - tmp10;
                }
                if (tmp10 + tmp12 < tmp15) {
                    tmp11 = tmp15 - (tmp10 + tmp12);
                }
                if ((tmp23 < 0.0f) && (tmp18 - tmp21 < tmp23)) {
                    tmp14 = tmp14 - tmp9;
                }
                tmp23 = tmp23 - tmp9;
                if (0.0f < tmp23) {
                    tmp23 = 0.0f;
                }
                if (tmp23 < tmp18 - tmp21) {
                    tmp4 = value->f_130;
                    tmp23 = tmp18 - tmp21;
                }  else {
                    tmp4 = value->f_130;
                }
                tmp19 = tmp23;
                r8u_call_001669c4(tmp4,&tmp19,0,0,0);
                if ((tmp22 < 0.0f) && (tmp24 - tmp20 < tmp22)) {
                    tmp15 = tmp15 - tmp11;
                }
                tmp22 = tmp22 - tmp11;
                if (0.0f < tmp22) {
                    tmp22 = 0.0f;
                }
                if (tmp22 < tmp24 - tmp20) {
                    tmp4 = value->f_130;
                    tmp22 = tmp24 - tmp20;
                }  else {
                    tmp4 = value->f_130;
                }
                tmp19 = tmp22;
                r8u_call_001669c4(tmp4,0,&tmp19,0,0);
                r8u_call_001a69bc(tmp14,tmp15,value2);
            }
        }
    }
    return;
}