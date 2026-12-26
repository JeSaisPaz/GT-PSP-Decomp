/* GT PSP EBOOT 0x0044253c - translated from EBOOT decompilation */
#include "r8u_t06.h"

void r8u_fn_0044253c(R8uV0044253c_0 * self, R8uV0044253c_1 * other, R8uV0044253c_2 * third)
{
    float tmp;

    tmp = other->f_0;
    if (!(third->f_0 < other->f_0)) {
        tmp = third->f_0;
    }
    self->f_0 = tmp;
    tmp = other->f_4;
    if (!(third->f_4 < other->f_4)) {
        tmp = third->f_4;
    }
    self->f_4 = tmp;
    tmp = other->f_8;
    if (!(third->f_8 < other->f_8)) {
        tmp = third->f_8;
    }
    self->f_8 = tmp;
    return;
}