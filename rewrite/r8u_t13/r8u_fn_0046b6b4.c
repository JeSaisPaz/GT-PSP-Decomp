/* GT PSP EBOOT 0x0046b6b4 - translated from EBOOT decompilation */
#include "r8u_t13.h"

extern u32 r8u_call_00374e7c(u32 p0, u32 p1, u32 p2);
extern u32 r8u_call_00375048(u32 p0);

void * r8u_fn_0046b6b4(R8uV0046b6b4_0 * self, R8uV0046b6b4_1 * value2, u32 value3, u32 value4, s32 value5)
{
    s32 tmp;
    u32 tmp2;

    (void)value4;

    tmp2 = 0;
    self->f_0 = -1;
    self->f_4 = -1;
    self->f_8 = 0;
    self->f_c = 0;
    self->f_10 = 0;
    self->f_14 = 0;
    self->f_18 = 0;
    self->f_1c = 0;
    if ((value5 != 0) && (tmp2 = 1, value5 != 1)) {
        tmp2 = 2;
    }
    tmp = r8u_call_00374e7c(value2->f_20,value3,tmp2);
    if (tmp == 0) {
        tmp = r8u_call_00375048(value2->f_20);
        self->f_0 = tmp;
        self->f_4 = tmp >> 0x1f;
        self->f_8 = 0;
        self->f_c = 0;
        self->f_10 = 0;
        self->f_14 = 0;
        self->f_18 = 0;
        self->f_1c = 0;
    }
    return self;
}