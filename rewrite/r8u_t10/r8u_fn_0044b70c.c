/* GT PSP EBOOT 0x0044b70c - translated from EBOOT decompilation */
#include "r8u_t10.h"

extern u32 r8u_call_00316c1c(void * p0);

u32 r8u_fn_0044b70c(R8uV0044b70c_0 * value, R8uV0044b70c_1 * value2)
{
    u8 tmp;
    s32 tmp2;
    R8uV0044b70c_2 * ptr;
    s32 tmp3;
    s32 tmp4;

    if ((value2->f_14 == value2->f_4) || (tmp2 = r8u_call_00316c1c((void *)(((u8 *)value2)+ 0x14)), tmp2 == 0)) {
        tmp = 0;
    }  else {
        ptr = GT_LOAD_P(R8uV0044b70c_2, value->f_8);
        tmp4 =( (u8 *)(GT_LOAD_P(void, value->f_c)) - ((u8 *)ptr)) >> 3;
        if (tmp4 < 1) {
            tmp = value->f_14;
        }  else {
            tmp3 = 0;
            do {
                tmp3 = tmp3 + 1;
                if ((ptr->f_0 <= tmp2) && (tmp2 <= ptr->f_4)) {
                    return (u8) (value->f_14);
                }
                ptr = (void *)(((s32 *)ptr)+ 2);
            }  while (tmp4 != tmp3);
            tmp = value->f_14;
        }
        tmp = tmp ^ 1;
    }
    return (u8) (tmp);
}