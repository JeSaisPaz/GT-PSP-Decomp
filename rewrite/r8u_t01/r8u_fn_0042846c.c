/* GT PSP EBOOT 0x0042846c - translated from EBOOT decompilation */
#include "r8u_t01.h"

extern void r8u_call_00257a78(void * p0, void * p1);
extern void r8u_call_0026572c(void * p0, void * p1);

void * r8u_fn_0042846c(R8uV0042846c_0 * value, void * value2, R8uV0042846c_1 * value3)
{
    for (;
    value != value2;
    value = (void *)(((u8 *)value)+ 0xc)) {
        if (value3 != 0) {
            r8u_call_0026572c(value3,value);
            value3->f_4 = value->f_4;
            r8u_call_00257a78((void *)(((u8 *)value3)+ 8),(void *)(((u8 *)value)+ 8));
        }
        value3 = (void *)(((u8 *)value3)+ 0xc);
    }
    return value3;
}