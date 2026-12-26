/* GT PSP EBOOT 0x00443208 - translated from EBOOT decompilation */
#include "r8u_t06.h"

void * r8u_fn_00443208(R8uV00443208_2 * self, R8uV00443208_2 * other, R8uV00443208_0 * third)
{
    R8uV00443208_1 * ptr;
    s32 tmp;
    s32 tmp2;
    R8uV00443208_2 * ptr2;
    s32 tmp3;
    s32 * ptr3;

    tmp = ((u8 *)other) - ((u8 *)self);
    if (0 < tmp >> 4) {
        tmp2 = third->f_0;
        if (tmp2 == self->f_0) {
            return self;
        }
        if (self->f_4 == tmp2) {
            return (void *)(((s32 *)self)+ 1);
        }
        if (self->f_8 == tmp2) {
            return (void *)(((s32 *)self)+ 2);
        }
        tmp3 = 0;
        ptr2 = self;
        if (self->f_c == tmp2) {
            return (void *)(((s32 *)self)+ 3);
        }  while( 1 ) {
            ptr3 = (void *)(((s32 *)ptr2)+ 7);
            self = (void *)(((s32 *)ptr2)+ 4);
            if ((tmp >> 4) + -1 == tmp3) break;
            tmp3 = tmp3 + 1;
            if (ptr2->f_10 == tmp2) {
                return self;
            }
            if (ptr2->f_14 == tmp2) {
                return (void *)(((s32 *)ptr2)+ 5);
            }
            if (ptr2->f_18 == tmp2) {
                return (void *)(((s32 *)ptr2)+ 6);
            }
            ptr = (void *)(((s32 *)ptr2)+ 7);
            ptr2 = self;
            if (tmp2 == ptr->f_0) {
                return ptr3;
            }
        }
        tmp = ((u8 *)other) - ((u8 *)self);
    }
    tmp = tmp >> 2;
    if (tmp == 2) {
        tmp = third->f_0;
    }  else {
        if (tmp != 3) {
            if (tmp != 1) {
                return other;
            }
            tmp = third->f_0;
            goto L_004432d4;
        }
        tmp = third->f_0;
        if (self->f_0 == tmp) {
            return self;
        }
        self = (void *)(((s32 *)self)+ 1);
    }
    if (self->f_0 == tmp) {
        return self;
    }
    self = (void *)(((s32 *)self)+ 1);
    L_004432d4: if (self->f_0 != tmp) {
        self = other;
    }
    return self;
}