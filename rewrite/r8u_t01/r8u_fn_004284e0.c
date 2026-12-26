/* GT PSP EBOOT 0x004284e0 - translated from EBOOT decompilation */
#include "r8u_t01.h"

extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void * r8u_call_0026623c(void * p0, void * p1);

void r8u_fn_004284e0(R8uV004284e0_0 * value, void * value2, R8uV004284e0_1 * value3)
{
    R8uV004284e0_0 * tmp;

    if (value != value2) {
        do {
            r8u_call_0026623c(value,value3);
            tmp = (void *)(((u8 *)value)+ 0xc);
            value->f_4 = value3->f_4;
            if ((void *)(((u8 *)value)+ 8 )!= (void *)(((u8 *)value3)+ 8)) {
                r8u_call_00257ad8((void *)(((u8 *)value)+ 8),value3->f_8);
            }
            value = tmp;
        }  while (tmp != value2);
    }
    return;
}