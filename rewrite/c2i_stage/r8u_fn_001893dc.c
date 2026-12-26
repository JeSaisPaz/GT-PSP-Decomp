/* GT PSP EBOOT 0x001893dc - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001669c4(void * p0, u32 p1, u32 p2, void * p3, void * p4);
extern void r8u_call_00167df8(void * p0);
extern void r8u_call_00180824(void * p0);
extern void r8u_call_001c86c0(void * p0);
extern u8 r8u_data_004b8030[];
extern u8 r8u_data_004b826c[];
extern u8 r8u_data_00570fdc[];

void r8u_fn_001893dc(R8uV001893dc_0 * self)
{
    u32 tmp = 0;
    u32 ptr[3];

    r8u_call_00167df8(self);
    GT_STORE_P(self->f_0 , r8u_data_004b8030);
    GT_STORE_P(self->f_38 , r8u_data_004b826c);
    r8u_call_00180824((void *)(((u32 *)self)+ 0x3c));
    r8u_call_001c86c0((void *)(((u32 *)self)+ 0x78));
    GT_STORE_P(self->f_1f4 , r8u_data_00570fdc);
    self->f_1e4 = 0;
    self->f_1e8 = 0;
    self->f_1e9 = 0;
    self->f_1ea = 0;
    self->f_1eb = 0;
    self->f_1ec = 0;
    self->f_1f0 = 0;
    ptr[0] = 0x43800000;
    tmp = 0x41c00000;
    r8u_call_001669c4(self,0,0,ptr,&tmp);
    return;
}