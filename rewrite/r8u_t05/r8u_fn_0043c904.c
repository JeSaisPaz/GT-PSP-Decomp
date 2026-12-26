/* GT PSP EBOOT 0x0043c904 - translated from EBOOT decompilation */
#include "r8u_t05.h"

void r8u_fn_0043c904(R8uV0043c904_0 * self, R8uV0043c904_0 * other, R8uV0043c904_1 * third)
{
    u32 tmp;
    u32 tmp2;
    u32 tmp3;

    if (self != other) {
        tmp = third->f_0;
        while( 1 ) {
            tmp2 = third->f_4;
            tmp3 = third->f_8;
            self->f_0 = tmp;
            self->f_4 = tmp2;
            self->f_8 = tmp3;
            self = (void *)(((u32 *)self)+ 3);
            if (other == self) break;
            tmp = third->f_0;
        }
    }
    return;
}