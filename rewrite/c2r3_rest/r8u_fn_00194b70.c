/* GT PSP EBOOT 0x00194b70 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_00190b6c(void * p0, u32);
extern void r8u_call_001d47e0(float p0, u32 p1, u32, u32);
extern void r8u_call_00257930(u32 p0);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ab8(void * p0, void * p1);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_00331254(u32 p0, u32 p1, u32 p2);
extern void r8u_call_003ecf4c(u32 p0, u32 p1, void * p2);
extern u8 r8u_data_004f2ed8[];

void r8u_fn_00194b70(R8uV00194b70_1 * value, u32 value2)
{
    R8uV00194b70_0 * tmp = 0;
    R8uV00194b70_1 * tmp2 = 0;
    s32 tmp3 = 0;
    u8 ptr[4];
    u32 tmp4 = 0;
    u32 tmp5 = 0;
    s32 tmp6 = 0;
    u32 tmp7 = 0;
    s32 tmp8 = 0;

    r8u_call_00190b6c(value, value2);
    if (value->f_154 == 0) {
        value->f_154 = 0;
    }  else {
        r8u_call_00257930(value->f_154);
        value->f_154 = 0;
    }
    value->f_130 = 0;
    tmp3 = 0;
    tmp = (void *)(((u8 *)value)+ 0x150);
    tmp2 = value;
    do {
        tmp6 = tmp->f_8;
        tmp7 = tmp->f_c;
        tmp8 = tmp->f_10;
        tmp3 = tmp3 + 1;
        tmp->f_8 = 0;
        tmp->f_c = 0;
        tmp->f_10 = 0;
        tmp = (void *)(((u8 *)tmp)+ 0xc);
        r8u_call_003ecf4c(tmp6,tmp7,ptr);
        if (tmp6 != 0) {
            r8u_call_00331254(tmp6,((tmp8 - tmp6) >> 2) << 2,4);
        }
        tmp2->f_170 = 0;
        tmp2 = (void *)(((u8 *)tmp2)+ 4);
    }  while (tmp3 != 2);
    value->f_178 = 0x3f800000;
    value->f_12c =(( value->f_12c) & 0xffffffe3)| 0x10;
    value->f_17c = 0;
    r8u_call_00257ab8(&tmp5,r8u_data_004f2ed8);
    if ((void *)((void *)(((u8 *)value)+ 0x180)) != (void *)&tmp5) {
        r8u_call_00257ad8((void *)((void *)(((u8 *)value)+ 0x180)),tmp5);
    }
    r8u_call_002579ec(&tmp5);
    if (value->f_184 != 0) {
        r8u_call_001d47e0(gt_fpu_from_bits(value->f_188), value->f_184, 0, 0);
    }
    r8u_call_00257ab8(&tmp4,r8u_data_004f2ed8);
    if ((void *)((void *)(((u8 *)value)+ 0x184)) != (void *)&tmp4) {
        r8u_call_00257ad8((void *)((void *)(((u8 *)value)+ 0x184)),tmp4);
    }
    r8u_call_002579ec(&tmp4);
    return;
}