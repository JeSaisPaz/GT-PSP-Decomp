/* GT PSP EBOOT 0x0042ace8 - translated from EBOOT decompilation */
#include "r8u_t01.h"

extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257a78(void * p0, void * p1);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_0042ab94(void * p0, u32 p1, u32 p2, void * p3, u32 p4);

void r8u_fn_0042ace8(R8uV0042ace8_0 * self, R8uV0042ace8_0 * other, u32 value3)
{
    s32 tmp;
    u8 ptr[4];
    u8 ptr2[12];

    tmp = ((u8 *)other) - ((u8 *)self);
    if (1 < tmp >> 2) {
        do {
            tmp = tmp + -4;
            other = (void *)(((u32 *)other)+ -1);
            r8u_call_00257a78(ptr2,other);
            if (other != self) {
                r8u_call_00257ad8(other,self->f_0);
            }
            r8u_call_00257a78(ptr,ptr2);
            r8u_call_0042ab94(self,0,tmp >> 2,ptr,value3);
            r8u_call_002579ec(ptr);
            r8u_call_002579ec(ptr2);
        }  while (1 < tmp >> 2);
    }
    return;
}