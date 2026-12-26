/* GT PSP EBOOT 0x0043e30c - translated from EBOOT decompilation */
#include "r8u_t05.h"

extern u32 r8u_call_00331fd8(u32 p0, u32 p1);

void * r8u_fn_0043e30c(u32 * self, void * value2, R8uV0043e30c_0 * third)
{
    s32 tmp;
    s32 tmp2;
    s32 tmp3;
    s32 tmp4;
    u32 tmp5;

    tmp4 =( (u8 *)(value2) - ((u8 *)self)) >> 3;
    if (0 < tmp4) {
        tmp5 = third->f_0;
        tmp3 =( (u8 *)(value2) - ((u8 *)self)) >> 4;
        do {
            tmp = r8u_call_00331fd8(tmp5,((u32 *)self)[tmp3 * 2]);
            tmp2 = tmp4 - tmp3;
            tmp4 = tmp3;
            if (-1 < tmp) {
                self = (void *)(((u32 *)self)+ tmp3 * 2 + 2);
                tmp4 = tmp2 + -1;
            }
            tmp3 = tmp4 >> 1;
        }  while (0 < tmp4);
    }
    return self;
}