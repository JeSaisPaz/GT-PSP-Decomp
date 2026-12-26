/* GT PSP EBOOT 0x0042836c - translated from EBOOT decompilation */
#include "r8u_t01.h"

extern void r8u_call_00257a78(void * p0, void * p1);
extern void r8u_call_0026572c(void * p0, void * p1);

void * r8u_fn_0042836c(R8uV0042836c_0 * value, void * value2, R8uV0042836c_1 * value3)
{
    R8uV0042836c_0 * tmp;

    if (value != value2) {
        do {
            tmp = (void *)(((u8 *)value)+ 0xc);
            if (value3 != 0) {
                r8u_call_0026572c(value3,value);
                value3->f_4 = value->f_4;
                r8u_call_00257a78((void *)(((u8 *)value3)+ 8),(void *)(((u8 *)value)+ 8));
            }
            value3 = (void *)(((u8 *)value3)+ 0xc);
            value = tmp;
        }  while (tmp != value2);
    }
    return value3;
}