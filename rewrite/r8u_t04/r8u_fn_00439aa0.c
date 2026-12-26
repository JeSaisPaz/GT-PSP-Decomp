/* GT PSP EBOOT 0x00439aa0 - translated from EBOOT decompilation */
#include "r8u_t04.h"

void r8u_fn_00439aa0(R8uV00439aa0_0 * self)
{
    R8uV00439aa0_0 * ptr;
    s32 tmp;

    self->f_6 = 0xffff;
    tmp = 1;
    self->f_0 = 0xffff;
    self->f_2 = 0xffff;
    self->f_4 = 0;
    self->f_8 = 0;
    ptr = self;
    do {
        ptr->f_14 = (short)tmp;
        tmp = tmp + 1;
        ptr->f_10 = 0xffff;
        ptr->f_12 = 0xffff;
        ptr->f_18 = 0xffff;
        ptr->f_1a = 0xffff;
        ptr->f_16 = 0;
        ptr = (void *)(((u16 *)ptr)+ 0x3e);
    }  while (tmp != 0x81);
    self->f_3d98 = 0xffff;
    return;
}