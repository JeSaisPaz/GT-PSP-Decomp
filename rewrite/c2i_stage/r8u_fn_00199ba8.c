/* GT PSP EBOOT 0x00199ba8 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001669c4(void * p0, u32 p1, u32 p2, void * p3, void * p4);
extern void r8u_call_0019e528(void * p0);
extern void r8u_call_00272aa0(void * p0);
extern u8 r8u_data_004c75f8[];
extern u8 r8u_data_004c7850[];

void r8u_fn_00199ba8(R8uV00199ba8_0 * self)
{
    u32 tmp = 0;
    u32 ptr[3];

    r8u_call_0019e528(self);
    GT_STORE_P(self->f_0 , r8u_data_004c75f8);
    GT_STORE_P(self->f_38 , r8u_data_004c7850);
    self->f_13c =(( self->f_13c) & 0xffffff83)| 3;
    self->f_130 = 0x42c80000;
    self->f_134 = 0x3f800000;
    self->f_120 = 0;
    self->f_124 = 0;
    self->f_128 = 0x42c80000;
    self->f_12c = 0;
    self->f_138 = 0;
    self->f_140 = 0;
    self->f_148 = 0;
    self->f_144 = 0;
    self->f_150 = 0;
    self->f_14c = 0;
    self->f_154 = 0;
    self->f_158 = 0;
    self->f_15c = 0;
    r8u_call_00272aa0((void *)(((u32 *)self)+ 0x58));
    r8u_call_00272aa0((void *)(((u32 *)self)+ 0x59));
    r8u_call_00272aa0((void *)(((u32 *)self)+ 0x5a));
    r8u_call_00272aa0((void *)(((u32 *)self)+ 0x5b));
    ptr[0] = 0x43800000;
    tmp = 0x41c00000;
    r8u_call_001669c4(self,0,0,ptr,&tmp);
    self->f_110 =( self->f_110) & 0xfffffffe;
    self->f_e0 = self->f_e0 | 0x20000;
    return;
}