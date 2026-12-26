/* GT PSP EBOOT 0x00192cbc - translated from EBOOT decompilation */
#include "c2r3_rest.h"
#include "../include/gt_fpu.h"

extern void * r8u_call_00192a18(float p0, void * p1, void * p2);
extern float r8u_call_00346708(void * p0);
extern void r8u_call_00346c30(void * p0, void * p1, void * p2);

void r8u_fn_00192cbc(R8uV00192cbc_0 * value)
{
    s32 tmp = 0;
    float tmp2 = 0;
    void * tmp3 = 0;
    float tmp4 = 0;
    u32 tmp5 = 0;
    u32 tmp6 = 0;
    u32 tmp7 = 0;
    u32 tmp8 = 0;
    u32 tmp9 = 0;
    u32 tmp10 = 0;
    u32 tmp11 = 0;
    u32 tmp12 = 0;
    u32 tmp13 = 0;
    u32 tmp14 = 0;

    (void)tmp8;
    (void)tmp10;
    (void)tmp12;

    tmp = 7;
    tmp3 = r8u_word_ptr(0.0f);
    value->f_20 = 0;
    r8u_call_00192a18(gt_fpu_from_bits(gt_u32_from_ptr(&tmp11)), value, value);
    do {
        tmp3 = r8u_word_ptr((void *)(((u8 *)tmp3)+ 0.125f));
        tmp = tmp + -1;
        r8u_call_00192a18(gt_fpu_from_bits(gt_u32_from_ptr(tmp3)),&tmp13,value);
        tmp10 = tmp14;
        tmp9 = tmp13;
        tmp4 = value->f_20;
        r8u_call_00346c30(&tmp9,&tmp9,&tmp11);
        tmp2 = (float)r8u_call_00346708(&tmp9);
        tmp11 = tmp13;
        tmp12 = tmp14;
        tmp4 = tmp4 + r8u_sqrt(tmp2);
        value->f_20 = tmp4;
    }  while (tmp != 0);
    r8u_call_00192a18(gt_fpu_from_bits(0x3f800000),&tmp5,value);
    tmp7 = tmp5;
    tmp8 = tmp6;
    r8u_call_00346c30(&tmp7,&tmp7,&tmp11);
    tmp3 = r8u_word_ptr((float)r8u_call_00346708(&tmp7));
    value->f_20 = tmp4 + r8u_sqrt(tmp3);
    return;
}