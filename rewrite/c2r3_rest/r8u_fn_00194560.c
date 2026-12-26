/* GT PSP EBOOT 0x00194560 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001906bc(void * p0);
extern void r8u_call_001d4a54(void * p0);
extern void r8u_call_00272aa0(void * p0);
extern u32 r8u_scalar_00488260;
extern u32 r8u_scalar_00488264;
extern u8 r8u_data_004c7e20[];
extern u8 r8u_data_004c8078[];

void r8u_fn_00194560(R8uV00194560_0 * self)
{
    u32 tmp = 0;
    R8uV00194560_1 * ptr = 0;
    s32 tmp2 = 0;

    r8u_call_001906bc(self);
    GT_STORE_P(self->f_0 , r8u_data_004c7e20);
    GT_STORE_P(self->f_38 , r8u_data_004c8078);
    ptr = (void *)(((u32 *)self)+ 0x56);
    tmp2 = 1;
    self->f_124 = 0x3e99999a;
    self->f_128 = 0x41200000;
    self->f_12c =(( self->f_12c) & 0xffffffe0)| 0x10;
    self->f_120 = 0;
    self->f_130 = 0;
    self->f_134 = 0;
    self->f_138 = 0;
    self->f_13c = 0;
    self->f_140 = 0;
    self->f_144 = 0;
    self->f_148 = 0;
    self->f_14c = 0;
    self->f_150 = 0;
    self->f_154 = 0;
    do {
        tmp2 = tmp2 + -1;
        ptr->f_0 = 0;
        ptr->f_4 = 0;
        ptr->f_8 = 0;
        tmp = r8u_scalar_00488260;
        ptr = (void *)(((u32 *)ptr)+ 3);
    }  while (tmp2 != -1);
    self->f_174 = r8u_scalar_00488264;
    self->f_170 = tmp;
    self->f_178 = 0x3f800000;
    self->f_17c = 0;
    r8u_call_00272aa0((void *)(((u32 *)self)+ 0x60));
    r8u_call_001d4a54((void *)(((u32 *)self)+ 0x61));
    self->f_188 = 0;
    return;
}