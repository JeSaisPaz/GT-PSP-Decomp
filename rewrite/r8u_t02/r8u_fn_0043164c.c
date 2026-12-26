/* GT PSP EBOOT 0x0043164c - translated from EBOOT decompilation */
#include "r8u_t02.h"

extern void r8u_call_00257a78(void * p0, void * p1);

void * r8u_fn_0043164c(R8uV0043164c_0 * self, R8uV0043164c_0 * other, R8uV0043164c_1 * third)
{
    R8uV0043164c_0 * ptr;

    if (self != other) {
        do {
            ptr = (void *)(((u32 *)self)+ 3);
            if (third != 0) {
                third->f_0 = self->f_0;
                r8u_call_00257a78((void *)(((u32 *)third)+ 1),(void *)(((u32 *)self)+ 1));
                third->f_8 = self->f_8;
            }
            third = (void *)(((u32 *)third)+ 3);
            self = ptr;
        }  while (other != ptr);
    }
    return third;
}