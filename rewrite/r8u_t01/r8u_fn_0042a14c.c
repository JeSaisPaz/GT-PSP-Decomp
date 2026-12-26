/* GT PSP EBOOT 0x0042a14c - translated from EBOOT decompilation */
#include "r8u_t01.h"

extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257a78(void * p0, void * p1);
extern void r8u_call_00257ad8(void * p0, u32 p1);

void * r8u_fn_0042a14c(R8uV0042a14c_0 * self, R8uV0042a14c_0 * other, R8uV0042a14c_0 * third)
{
    u32 ptr[4];

    while (self != other) {
        r8u_call_00257a78(ptr,self);
        if (self != third) {
            r8u_call_00257ad8(self,third->f_0);
        }
        self = (void *)(((u32 *)self)+ 1);
        if (third != (void *)ptr) {
            r8u_call_00257ad8(third,ptr[0]);
        }
        third = (void *)(((u32 *)third)+ 1);
        r8u_call_002579ec(ptr);
    }
    return third;
}