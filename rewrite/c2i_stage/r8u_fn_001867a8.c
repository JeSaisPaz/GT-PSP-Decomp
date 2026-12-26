/* GT PSP EBOOT 0x001867a8 - translated from EBOOT decompilation */
#include "c2r3_rest.h"
#include "../include/gt_fpu.h"

extern void r8u_call_001659d8(void * p0, u32 p1);
extern void r8u_call_0016635c(void * p0, u32 p1, u32 p2, void * p3, void * p4);
extern void r8u_call_0017fb2c(void * p0, void * p1, void * p2);
extern void r8u_call_00184f24(void * p0, u32 p1);
extern u32 r8u_call_001c8040(void * p0, u32 p1);
extern void r8u_call_0024979c(void * p0, u32 p1, u32 p2, u32 p3, u32 p4);
extern void r8u_call_00257b7c(void * p0);
extern u32 r8u_call_0035c804(void * p0, u32 p1);
extern void r8u_call_0038142c(void * p0, void * p1);
extern void * r8u_call_003815e0(void * p0, void * p1);
extern GT_PTR32(R8uV001867a8_1) r8u_scalar_004f28e8;
extern u8 r8u_data_0049f9b4[];
extern u8 r8u_data_00570fd0[];

void r8u_fn_001867a8(R8uV001867a8_0 * value, u32 value2)
{
    s32 tmp = 0;
    float tmp2 = 0;
    u8 ptr[4];
    void * tmp3 = 0;
    float tmp4 = 0;
    float tmp5 = 0;

    if (value->f_1b4 != '\0') {
        value->f_1b4 = 0;
        value->f_1ac = value->f_130;
        value->f_1b0 = value->f_134;
        r8u_call_0017fb2c((void *)(((u8 *)value)+ 0xf0),GT_LOAD_P(R8uV001867a8_1, r8u_scalar_004f28e8),value);
        tmp = value->f_1e0;
        if (tmp == 0) {
            r8u_call_00257b7c(r8u_data_0049f9b4);
        }
        r8u_call_001c8040(&tmp3,tmp);
        r8u_call_003815e0((void *)(((u8 *)value)+ 500),&tmp3);
        if (((void *)((void *)(r8u_off((void *)(tmp3), -12))) != (void *)r8u_data_00570fd0) && (tmp = r8u_call_0035c804((void *)(r8u_off((void *)(tmp3), -4)),0xffffffff), tmp < 1)) {
            r8u_call_0038142c((void *)((void *)(r8u_off((void *)(tmp3), -12))),ptr);
        }
        r8u_call_0024979c(GT_LOAD_P(R8uV001867a8_1, r8u_scalar_004f28e8),value->f_1f4,0,0,1);
        value->f_1ec = gt_fpu_from_bits(GT_LOAD_P(R8uV001867a8_1, r8u_scalar_004f28e8)->f_34);
        value->f_1f0 = gt_fpu_from_bits(GT_LOAD_P(R8uV001867a8_1, r8u_scalar_004f28e8)->f_38);
        if (value->f_1e9 != '\0') {
            r8u_call_0016635c(value,0,0,&tmp4,&tmp5);
            if (tmp4 < value->f_1ec) {
                value->f_1ac = (tmp4 / value->f_1ec) * value->f_130;
                tmp2 = value->f_1f0;
            }  else {
                tmp2 = value->f_1f0;
            }
            if (tmp5 < tmp2) {
                value->f_1b0 = (tmp5 / tmp2) * value->f_134;
            }
        }
        r8u_call_00184f24(value,1);
    }
    r8u_call_001659d8(value,value2);
    return;
}