/* GT PSP EBOOT 0x00189f5c - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_call_0018049c(void * p0, void * p1);
extern void r8u_call_00191138(void * p0, void * p1);
extern void * r8u_call_003815e0(void * p0, void * p1);

void r8u_fn_00189f5c(R8uV00189f5c_2 * value, R8uV00189f5c_2 * value2)
{
    u32 tmp = 0;
    u32 tmp2 = 0;
    u32 tmp3 = 0;
    u32 tmp4 = 0;
    void * tmp5 = 0;
    void * tmp6 = 0;
    R8uV00189f5c_2 * tmp7 = 0;
    R8uV00189f5c_2 * tmp8 = 0;
    s32 tmp9 = 0;
    u32 tmp10 = 0;
    u32 tmp11 = 0;

    r8u_call_00191138(value, value2);
    if (value2 != 0) {
        r8u_call_0018049c((void *)(((u8 *)value)+ 0x130),(void *)(((u8 *)value2)+ 0x130));
        tmp = value2->f_224;
        value->f_220 = value2->f_220;
        tmp9 = 0;
        value->f_224 = tmp;
        tmp6 = (void *)(((u8 *)value2)+ 0x228);
        tmp5 = (void *)(((u8 *)value)+ 0x228);
        tmp7 = value;
        tmp8 = value2;
        do {
            r8u_call_003815e0(tmp5,tmp6);
            tmp9 = tmp9 + 1;
            tmp5 = (void *)(((u8 *)tmp5)+ 4);
            tmp7->f_428 = tmp8->f_428;
            tmp6 = (void *)(((u8 *)tmp6)+ 4);
            tmp8 = (void *)(((u8 *)tmp8)+ 1);
            tmp7 = (void *)(((u8 *)tmp7)+ 1);
        }  while (tmp9 != 0x80);
        tmp = value2->f_4a8;
        tmp2 = value2->f_4ac;
        tmp11 = value2->f_4b0;
        tmp3 = value2->f_4b4;
        tmp10 = value2->f_4b8;
        tmp4 = value2->f_4bc;
        value->f_4c0 = value2->f_4c0;
        value->f_4a8 = tmp;
        value->f_4ac = tmp2;
        value->f_4b0 = tmp11;
        value->f_4b4 = tmp3;
        value->f_4b8 = tmp10;
        value->f_4bc = tmp4;
    }
    return;
}