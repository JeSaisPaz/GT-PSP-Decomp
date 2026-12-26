/* GT PSP EBOOT 0x0044b134 - translated from EBOOT decompilation */
#include "r8u_t10.h"

void * r8u_fn_0044b134(R8uV0044b134_0 * self, R8uV0044b134_0 * other, R8uV0044b134_1 * third)
{
    u32 tmp;
    R8uV0044b134_0 * ptr;

    if (self != other) {
        do {
            ptr = (void *)(((u32 *)self)+ 2);
            if (third != 0) {
                tmp = self->f_0;
                third->f_4 = self->f_4;
                third->f_0 = tmp;
            }
            third = (void *)(((u32 *)third)+ 2);
            self = ptr;
        }  while (ptr != other);
    }
    return third;
}