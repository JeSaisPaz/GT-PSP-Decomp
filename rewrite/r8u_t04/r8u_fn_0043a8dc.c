/* GT PSP EBOOT 0x0043a8dc - translated from EBOOT decompilation */
#include "r8u_t04.h"

extern void r8u_call_0043a7e0(void * p0, void * p1);

void r8u_fn_0043a8dc(R8uV0043a8dc_0 * self, R8uV0043a8dc_0 * other)
{
    R8uV0043a8dc_0 pending;
    u32 tmp;
    R8uV0043a8dc_0 * ptr;
    u32 * ptr2;
    s32 tmp2;
    R8uV0043a8dc_0 * ptr3;
    s32 tmp3;

    if (self != other) {
        ptr3 = (void *)(((u32 *)self)+ 2);
        tmp3 = ((u8 *)ptr3) - ((u8 *)self);
        if (ptr3 != other) {
            do {
                pending.f_4 = ptr3->f_4;
                pending.f_0 = ptr3->f_0;
                if (pending.f_4 < self->f_4) {
                    if (0 < tmp3 >> 3) {
                        tmp2 = 0;
                        ptr = ptr3;
                        ptr2 = (void *)(((u32 *)ptr3)+ 2);
                        do {
                            tmp = ((u32 *)ptr)[-1];
                            tmp2 = tmp2 + 1;
                            ((u32 *)ptr2)[-2] = ((u32 *)ptr)[-2];
                            ((u32 *)ptr2)[-1] = tmp;
                            ptr = (void *)(((u32 *)ptr)+ -2);
                            ptr2 = (void *)(((u32 *)ptr2)+ -2);
                        }  while (tmp3 >> 3 != tmp2);
                    }
                    self->f_0 = pending.f_0;
                    self->f_4 = pending.f_4;
                }  else {
                    r8u_call_0043a7e0(ptr3,&pending);
                }
                ptr3 = (void *)(((u32 *)ptr3)+ 2);
                tmp3 = tmp3 + 8;
            }  while (other != ptr3);
        }
    }
    return;
}