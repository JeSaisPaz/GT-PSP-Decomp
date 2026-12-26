/* GT PSP EBOOT 0x00437f2c - translated from EBOOT decompilation */
#include "r8u_t02.h"

extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257b5c(void * p0);
extern void r8u_call_00331254(u32 p0, u32 p1, u32 p2);
extern void r8u_call_004311dc(u32 p0, u32 p1, void * p2);
extern u8 r8u_data_004d1e30[];
extern u8 r8u_data_004d1e80[];

void r8u_fn_00437f2c(R8uV00437f2c_0 * self)
{
    s32 tmp;
    u8 ptr[16];

    GT_STORE_P(self->f_0 , r8u_data_004d1e80);
    r8u_call_004311dc(self->f_14,self->f_18,ptr);
    tmp = self->f_14;
    if (tmp != 0) {
        r8u_call_00331254(tmp,((self->f_1c - tmp) >> 2) << 2,4);
    }
    GT_STORE_P(self->f_0 , r8u_data_004d1e30);
    r8u_call_002579ec((void *)(((u32 *)self)+ 3));
    r8u_call_00257b5c(self);
    return;
}