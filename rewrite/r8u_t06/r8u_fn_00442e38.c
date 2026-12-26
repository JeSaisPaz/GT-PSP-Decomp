/* GT PSP EBOOT 0x00442e38 - translated from EBOOT decompilation */
#include "r8u_t06.h"

void * r8u_fn_00442e38(R8uV00442e38_2 * self, R8uV00442e38_2 * other, R8uV00442e38_0 * third)
{
    R8uV00442e38_1 * ptr;
    s32 tmp;
    s32 tmp2;
    R8uV00442e38_2 * ptr2;
    s32 tmp3;
    s16 * ptr3;

    tmp = ((u8 *)other) - ((u8 *)self);
    if (0 < tmp >> 3) {
        tmp2 = third->f_0;
        if (tmp2 == self->f_0) {
            return self;
        }
        if (self->f_2 == tmp2) {
            return (void *)(((s16 *)self)+ 1);
        }
        if (self->f_4 == tmp2) {
            return (void *)(((s16 *)self)+ 2);
        }
        tmp3 = 0;
        ptr2 = self;
        if (self->f_6 == tmp2) {
            return (void *)(((s16 *)self)+ 3);
        }  while( 1 ) {
            ptr3 = (void *)(((s16 *)ptr2)+ 7);
            self = (void *)(((s16 *)ptr2)+ 4);
            if ((tmp >> 3) + -1 == tmp3) break;
            tmp3 = tmp3 + 1;
            if (ptr2->f_8 == tmp2) {
                return self;
            }
            if (ptr2->f_a == tmp2) {
                return (void *)(((s16 *)ptr2)+ 5);
            }
            if (tmp2 == ptr2->f_c) {
                return (void *)(((s16 *)ptr2)+ 6);
            }
            ptr = (void *)(((s16 *)ptr2)+ 7);
            ptr2 = self;
            if (tmp2 == ptr->f_0) {
                return ptr3;
            }
        }
        tmp = ((u8 *)other) - ((u8 *)self);
    }
    tmp = tmp >> 1;
    if (tmp == 2) {
        tmp = third->f_0;
    }  else {
        if (tmp != 3) {
            if (tmp != 1) {
                return other;
            }
            tmp = third->f_0;
            goto L_00442f08;
        }
        tmp = third->f_0;
        if (self->f_0 == tmp) {
            return self;
        }
        self = (void *)(((s16 *)self)+ 1);
    }
    if (self->f_0 == tmp) {
        return self;
    }
    self = (void *)(((s16 *)self)+ 1);
    L_00442f08: if (self->f_0 != tmp) {
        self = other;
    }
    return self;
}