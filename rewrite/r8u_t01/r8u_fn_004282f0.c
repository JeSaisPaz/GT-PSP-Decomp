/* GT PSP EBOOT 0x004282f0 - translated from EBOOT decompilation */
#include "r8u_t01.h"

extern void r8u_call_00257a78(void * p0, void * p1);
extern void r8u_call_0026572c(void * p0, void * p1);

void r8u_fn_004282f0(R8uV004282f0_0 * value, s32 value2, R8uV004282f0_1 * value3)
{
    s32 tmp;

    if (value2 != 0) {
        tmp = 0;
        do {
            tmp = tmp + 1;
            if (value != 0) {
                r8u_call_0026572c(value,value3);
                value->f_4 = value3->f_4;
                r8u_call_00257a78((void *)(((u8 *)value)+ 8),(void *)(((u8 *)value3)+ 8));
            }
            value = (void *)(((u8 *)value)+ 0xc);
        }  while (value2 != tmp);
    }
    return;
}