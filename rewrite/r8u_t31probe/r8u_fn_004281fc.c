/* GT PSP EBOOT 0x004281fc - translated from EBOOT decompilation */
#include "r8u_t31probe.h"

extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void * r8u_call_0026623c(void * p0, void * p1);
extern void r8u_call_00427500(void * p0, void * p1, void * p2);

void * r8u_fn_004281fc(R8uV004281fc_2 * value, R8uV004281fc_1 * value2, R8uV004281fc_0 * value3)
{
    s32 tmp;
    R8uV004281fc_0 * tmp2;
    R8uV004281fc_1 * tmp3;
    R8uV004281fc_0 * tmp4;
    s32 tmp5;
    u8 ptr[16];

    tmp = ((s32) ((u32) (((u8 *)(value->f_4) - (u8 *)(value3)) >> 2) * 0xaaaaaaabu));
    tmp3 = value2;
    if (0 < tmp) {
        tmp5 = 0;
        tmp4 = value3;
        do {
            r8u_call_0026623c(tmp3,tmp4);
            tmp2 = (void *)(((u8 *)tmp3)+ 8);
            tmp3->f_4 = tmp4->f_4;
            tmp5 = tmp5 + 1;
            tmp3 = (void *)(((u8 *)tmp3)+ 0xc);
            if (tmp2 != (void *)(((u8 *)tmp4)+ 8)) {
                r8u_call_00257ad8(tmp2,tmp4->f_8);
            }
            tmp4 = (void *)(((u8 *)tmp4)+ 0xc);
        }  while (tmp != tmp5);
    }
    r8u_call_00427500(tmp3,value->f_4,ptr);
    value->f_4 = value->f_4 - (((u8 *)(value3) - (u8 *)(value2)) & 0xfffffffcU);
    return value2;
}