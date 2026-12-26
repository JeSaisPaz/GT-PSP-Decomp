/* GT PSP EBOOT 0x001a1bcc - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_00166824(void * p0, u32 p1);
extern void r8u_call_0019e528(void * p0);
extern void r8u_call_00257ab8(void * p0, void * p1);
extern void r8u_call_00381eb8(void * p0, void * p1, void * p2);
extern u8 r8u_data_004a0f10[];
extern u8 r8u_data_004b6d20[];
extern u8 r8u_data_004b6f78[];
extern u8 r8u_data_004f2ed8[];
extern u8 r8u_data_00570fdc[];
extern u8 r8u_scalar_004ef8f0;

void r8u_fn_001a1bcc(R8uV001a1bcc_0 * self)
{
    u32 tmp = 0;
    u32 tmp2 = 0;
    u8 ptr[16];

    r8u_call_0019e528(self);
    GT_STORE_P(self->f_0 , r8u_data_004b6d20);
    GT_STORE_P(self->f_38 , r8u_data_004b6f78);
    self->f_120 = 0;
    self->f_124 = 0;
    r8u_call_00381eb8((void *)(((u32 *)self)+ 0x4a),r8u_data_004a0f10,ptr);
    tmp = self->f_138;
    self->f_138 =(tmp & 0xffffff90)| 0x10;
    GT_STORE_P(self->f_130 , r8u_data_00570fdc);
    GT_STORE_P(self->f_12c , r8u_data_00570fdc);
    self->f_134 = 0;
    tmp2 = (u32)r8u_scalar_004ef8f0;
    GT_STORE_P(self->f_13c , (void *)(((u32 *)self)+ 0x4f));
    self->f_138 =(tmp & 0xfffffd10)| 0x10 | (tmp2 & 1) << 7 | 0x100;
    GT_STORE_P(self->f_140 , (void *)(((u32 *)self)+ 0x4f));
    self->f_144 = 0;
    self->f_148 = 0;
    self->f_14c = 0;
    r8u_call_00257ab8((void *)(((u32 *)self)+ 0x54),r8u_data_004f2ed8);
    self->f_168 = 0;
    GT_STORE_P(self->f_164 , (void *)(((u32 *)self)+ 0x56));
    self->f_158 = 0;
    self->f_15c = 0;
    GT_STORE_P(self->f_160 , (void *)(((u32 *)self)+ 0x56));
    GT_STORE_P(self->f_17c , (void *)(((u32 *)self)+ 0x5c));
    self->f_170 = 0;
    self->f_180 = 0;
    self->f_174 = 0;
    GT_STORE_P(self->f_178 , (void *)(((u32 *)self)+ 0x5c));
    self->f_110 = self->f_110 | 1;
    r8u_call_00166824(self,0);
    self->f_60 = self->f_60 | 8;
    return;
}