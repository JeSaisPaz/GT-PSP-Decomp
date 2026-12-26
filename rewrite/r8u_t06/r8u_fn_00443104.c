/* GT PSP EBOOT 0x00443104 - translated from EBOOT decompilation */
#include "r8u_t06.h"

void * r8u_fn_00443104(R8uV00443104_0 * self, R8uV00443104_0 * other, R8uV00443104_1 * third)
{
    u16 tmp;
    u16 tmp2;
    u16 tmp3;
    R8uV00443104_0 * ptr;

    if (self != other) {
        do {
            ptr = (void *)(((u16 *)self)+ 4);
            if (third != 0) {
                tmp = self->f_6;
                tmp2 = self->f_2;
                tmp3 = self->f_4;
                third->f_0 = self->f_0;
                third->f_2 = tmp2;
                third->f_4 = tmp3;
                third->f_6 = tmp;
            }
            third = (void *)(((u16 *)third)+ 4);
            self = ptr;
        }  while (other != ptr);
    }
    return third;
}