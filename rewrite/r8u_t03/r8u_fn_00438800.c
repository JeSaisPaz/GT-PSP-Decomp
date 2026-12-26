/* GT PSP EBOOT 0x00438800 - translated from EBOOT decompilation */
#include "r8u_t03.h"

void * r8u_fn_00438800(R8uV00438800_0 * self, R8uV00438800_0 * other, R8uV00438800_1 * third)
{
    u32 tmp;
    u32 tmp2;
    R8uV00438800_0 * ptr;

    if (self != other) {
        do {
            ptr = (void *)(((u32 *)self)+ 3);
            if (third != 0) {
                tmp = self->f_0;
                tmp2 = self->f_4;
                third->f_8 = self->f_8;
                third->f_0 = tmp;
                third->f_4 = tmp2;
            }
            third = (void *)(((u32 *)third)+ 3);
            self = ptr;
        }  while (other != ptr);
    }
    return third;
}