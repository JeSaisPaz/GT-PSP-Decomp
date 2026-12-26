/* GT PSP EBOOT 0x00443034 - translated from EBOOT decompilation */
#include "r8u_t06.h"

void * r8u_fn_00443034(R8uV00443034_0 * self, R8uV00443034_0 * other, R8uV00443034_1 * third)
{
    u32 tmp;
    u32 tmp2;
    u32 tmp3;
    R8uV00443034_0 * ptr;
    R8uV00443034_1 * ptr2;
    R8uV00443034_1 * ptr3;

    if (self != other) {
        do {
            if (third != 0) {
                ptr = self;
                ptr2 = third;
                do {
                    tmp = ptr->f_4;
                    tmp2 = ptr->f_8;
                    tmp3 = ptr->f_c;
                    ptr2->f_0 = ptr->f_0;
                    ptr = (void *)(((u32 *)ptr)+ 4);
                    ptr3 = (void *)(((u32 *)ptr2)+ 4);
                    ptr2->f_4 = tmp;
                    ptr2->f_8 = tmp2;
                    ptr2->f_c = tmp3;
                    ptr2 = ptr3;
                }  while (ptr != (void *)(((u32 *)self)+ 0x14));
                ptr3->f_0 = ptr->f_0;
            }
            self = (void *)(((u32 *)self)+ 0x15);
            third = (void *)(((u32 *)third)+ 0x15);
        }  while (other != self);
    }
    return third;
}