/* GT PSP EBOOT 0x00197c2c - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_0016fb94(void * p0);
extern void r8u_call_00257ab8(void * p0, void * p1);
extern void r8u_call_00272aa0(void * p0);
extern u8 r8u_data_004c7a90[];
extern u8 r8u_data_004f2ed8[];

void r8u_fn_00197c2c(R8uV00197c2c_0 * self)
{
    r8u_call_0016fb94(self);
    GT_STORE_P(self->f_0 , r8u_data_004c7a90);
    self->f_28 = 0;
    self->f_2c = 0;
    self->f_34 = 0;
    self->f_30 = 0;
    r8u_call_00272aa0((void *)(((u32 *)self)+ 0xe));
    r8u_call_00257ab8((void *)(((u32 *)self)+ 0xf),r8u_data_004f2ed8);
    self->f_40 = 0;
    return;
}