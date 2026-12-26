/* GT PSP EBOOT 0x00442594 - translated from EBOOT decompilation */
#include "r8u_t06.h"

void r8u_fn_00442594(R8uV00442594_0 * self, R8uV00442594_1 * other, R8uV00442594_2 * third)
{
    float tmp;

    tmp = other->f_0;
    if (!(other->f_0 < third->f_0)) {
        tmp = third->f_0;
    }
    self->f_0 = tmp;
    tmp = other->f_4;
    if (!(other->f_4 < third->f_4)) {
        tmp = third->f_4;
    }
    self->f_4 = tmp;
    tmp = other->f_8;
    if (!(other->f_8 < third->f_8)) {
        tmp = third->f_8;
    }
    self->f_8 = tmp;
    return;
}