/* GT PSP EBOOT 0x0044a7b0 - translated from EBOOT decompilation */
#include "r8u_t09.h"

extern void r8u_call_0044923c(void * p0, u32 p1, u32 p2);
extern u32 r8u_call_0044a6b0(u32 p0);

void * r8u_fn_0044a7b0(R8uV0044a7b0_0 * self, u32 value2, u32 value3)
{
    s32 tmp;

    (void)value2;

    tmp = r8u_call_0044a6b0(value3);
    if (tmp == 0) {
        self->f_0 = 0;
        self->f_4 = 0;
        self->f_8 = 0;
    }  else {
        self->f_0 = 0;
        self->f_4 = 0;
        self->f_8 = 0;
        r8u_call_0044923c(self,tmp,0);
    }
    return self;
}