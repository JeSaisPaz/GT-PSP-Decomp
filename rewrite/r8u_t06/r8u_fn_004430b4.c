/* GT PSP EBOOT 0x004430b4 - translated from EBOOT decompilation */
#include "r8u_t06.h"

void * r8u_fn_004430b4(R8uV004430b4_0 * self, R8uV004430b4_0 * other, R8uV004430b4_1 * third)
{
    u16 tmp;
    u16 tmp2;
    R8uV004430b4_0 * ptr;

    if (self != other) {
        do {
            ptr = (void *)(((u16 *)self)+ 3);
            if (third != 0) {
                tmp = self->f_0;
                tmp2 = self->f_2;
                third->f_4 = self->f_4;
                third->f_0 = tmp;
                third->f_2 = tmp2;
            }
            third = (void *)(((u16 *)third)+ 3);
            self = ptr;
        }  while (other != ptr);
    }
    return third;
}