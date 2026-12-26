/* GT PSP EBOOT 0x00439b68 - translated from EBOOT decompilation */
#include "r8u_t04.h"

void * r8u_fn_00439b68(R8uV00439b68_0 * self)
{
    s16 tmp;
    s32 tmp2;
    s16 * ptr;

    tmp = self->f_4;
    tmp2 = (s32)tmp;
    ptr = 0;
    if (-1 < tmp2) {
        ptr = (void *)(((s16 *)self)+ tmp2 * 0x3e + 6);
        self->f_4 = ((s16 *)self)[tmp2 * 0x3e + 10];
        ((s16 *)self)[tmp2 * 0x3e + 8] = self->f_2;
        ((s16 *)self)[tmp2 * 0x3e + 10] = -1;
        ((s16 *)self)[tmp2 * 0x3e + 9] = -1;
        if (self->f_0 < 0) {
            self->f_0 = tmp;
        }
        if (-1 < self->f_2) {
            ((s16 *)self)[self->f_2 * 0x3e + 9] = tmp;
        }
        self->f_2 = tmp;
        self->f_8 = self->f_8 + 1;
    }
    return ptr;
}