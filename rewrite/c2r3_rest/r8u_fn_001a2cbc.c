/* GT PSP EBOOT 0x001a2cbc - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_00257ab8(void * p0, void * p1);
extern void r8u_call_00272acc(void * p0);
extern u8 r8u_data_004b6f98[];
extern u8 r8u_data_004f2ed8[];

void r8u_fn_001a2cbc(R8uV001a2cbc_0 * self, u32 value2)
{
    u32 ptr[4];

    r8u_call_00272acc(self);
    GT_STORE_P(self->f_0 , r8u_data_004b6f98);
    ptr[0] = value2;
    r8u_call_00257ab8((void *)(((u32 *)self)+ 5),ptr);
    self->f_1c = 2;
    self->f_18 = 3;
    r8u_call_00257ab8((void *)(((u32 *)self)+ 8),r8u_data_004f2ed8);
    r8u_call_00257ab8((void *)(((u32 *)self)+ 9),r8u_data_004f2ed8);
    r8u_call_00257ab8((void *)(((u32 *)self)+ 10),r8u_data_004f2ed8);
    r8u_call_00257ab8((void *)(((u32 *)self)+ 0xb),r8u_data_004f2ed8);
    r8u_call_00257ab8((void *)(((u32 *)self)+ 0xc),r8u_data_004f2ed8);
    r8u_call_00257ab8((void *)(((u32 *)self)+ 0xd),r8u_data_004f2ed8);
    self->f_38 = 3;
    return;
}