/* GT PSP EBOOT 0x004425ec - translated from EBOOT decompilation */
#include "r8u_t06.h"

void r8u_fn_004425ec(R8uV004425ec_0 * self, R8uV004425ec_1 * other, R8uV004425ec_2 * third)
{
    u32 tmp;
    u32 tmp2;
    u32 tmp3;

    tmp = 0x3f800000;
    tmp3 = 0x3f800000;
    tmp2 = 0x3f800000;
    if (!(other->f_0 < third->f_0)) {
        tmp = 0;
    }
    self->f_0 = tmp;
    if (!(other->f_4 < third->f_4)) {
        tmp3 = 0;
    }
    self->f_4 = tmp3;
    if (!(other->f_8 < third->f_8)) {
        tmp2 = 0;
    }
    self->f_8 = tmp2;
    return;
}