/* GT PSP EBOOT 0x0043ad78 - translated from EBOOT decompilation */
#include "r8u_t04.h"

extern void r8u_call_0043a6f0(void * p0, u32 p1, u32 p2, void * p3);

void r8u_fn_0043ad78(R8uV0043ad78_0 * self, u32 * other)
{
    u32 tmp;
    s32 tmp2;
    R8uV0043ad78_1 * ptr;
    u32 pair[2] = { 0 };


    tmp2 = ((u8 *)other) - ((u8 *)self);
    if (1 < tmp2 >> 3) {
        ptr = (void *)(((u32 *)other)+ -1);
        do {
            tmp2 = tmp2 + -8;
            pair[0] = ((u32 *)ptr)[-1];
            pair[1] = ptr->f_0;
            tmp = self->f_4;
            ((u32 *)other)[-2] = self->f_0;
            ((u32 *)other)[-1] = tmp;
            r8u_call_0043a6f0(self,0,tmp2 >> 3,pair);
            ptr = (void *)(((u32 *)ptr)+ -2);
            other = (void *)(((u32 *)other)+ -2);
        }  while (1 < tmp2 >> 3);
    }
    return;
}