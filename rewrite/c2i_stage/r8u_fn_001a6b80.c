/* GT PSP EBOOT 0x001a6b80 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_00165b98(u32 p0, void * p1, void * p2, void * p3, void * p4);
extern u32 r8u_call_0019f130(u32 p0);
extern void r8u_call_001a4a78(void * p0, void * p1, void * p2);
extern u32 r8u_call_001a648c(void * p0);
extern void r8u_call_003304e0(void * p0);
extern void r8u_call_0033057c(void * p0);
extern u8 r8u_data_004f0a2c[];

void r8u_fn_001a6b80(R8uV001a6b80_0 * value, s32 value2)
{
    s32 tmp = 0;
    float tmp2 = 0;
    float ptr[3];
    float tmp3 = 0;
    float tmp4 = 0;
    float tmp5 = 0;
    float tmp6 = 0;

    tmp = r8u_call_001a648c(value);
    if (value2 != 0) {
        tmp = r8u_call_0019f130(value2);
    }
    tmp3 = 0.0f;
    tmp4 = 0.0f;
    tmp5 = 0.0f;
    tmp6 = 0.0f;
    if (tmp == 0) {
        if ((void *)&tmp3 != (void *)((void *)(((u8 *)value)+ 0xa0))) {
            tmp6 = value->f_ac;
            tmp3 = value->f_a0;
            tmp4 = value->f_a4;
            tmp5 = value->f_a8;
        }
    }  else {
        r8u_call_00165b98(tmp,&tmp3,&tmp4,&tmp5,&tmp6);
    }
    ptr[0] = tmp4 + tmp6 * 0.5f;
    tmp2 = tmp3 + tmp5 * 0.5f;
    r8u_call_001a4a78(value,&tmp2,ptr);
    r8u_call_003304e0(r8u_data_004f0a2c);
    value->f_e8 = ptr[0];
    value->f_e4 = tmp2;
    r8u_call_0033057c(r8u_data_004f0a2c);
    return;
}