/* GT PSP EBOOT 0x0019dda4 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001d2684(void * p0);
extern void r8u_call_001d36a8(void * p0);
extern void r8u_call_001d4e2c(void * p0);
extern u32 r8u_call_00257c20(u32 p0, u32 p1);
extern void r8u_call_003e2d44(u32 p0, u32 p1, void * p2, void * p3);
extern u8 r8u_data_004c73f0[];
extern u8 r8u_data_004c75dc[];
extern u8 r8u_data_004ca6e0[];

void r8u_fn_0019dda4(R8uV0019dda4_0 * self)
{
    u32 tmp = 0;
    u8 ptr[4];
    GT_PTR32(unsigned char) ptr2[8];
    u32 tmp2 = 0;
    u32 tmp3 = 0;

    (void)tmp2;
    (void)tmp3;

    r8u_call_001d4e2c(self);
    GT_STORE_P(self->f_0 , r8u_data_004c73f0);
    GT_STORE_P(self->f_38 , r8u_data_004c75dc);
    self->f_a8 = 0;
    self->f_ac = 0;
    self->f_b0 = 0;
    tmp = r8u_call_00257c20(0,4);
    self->f_a8 = tmp;
    self->f_ac = tmp;
    self->f_b0 = tmp;
    r8u_call_001d36a8(ptr2);
    GT_STORE_P(ptr2[0], r8u_data_004ca6e0);
    tmp2 = 0;
    tmp3 = 0;
    r8u_call_003e2d44(tmp,0,ptr2,ptr);
    GT_STORE_P(ptr2[0], r8u_data_004ca6e0);
    r8u_call_001d2684(ptr2);
    self->f_ac = self->f_a8;
    self->f_b4 = 0;
    return;
}