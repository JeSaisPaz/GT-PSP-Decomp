/* GT PSP EBOOT 0x0018cffc - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_00180824(void * p0);
extern void r8u_call_00190fd4(void * p0);
extern void r8u_call_00257ab8(void * p0, void * p1);
extern u8 r8u_data_004c8840[];
extern u8 r8u_data_004c8a9c[];
extern u8 r8u_data_004f2ed8[];
extern u8 r8u_data_00570fdc[];

void r8u_fn_0018cffc(R8uV0018cffc_0 * self)
{
    R8uV0018cffc_1 * ptr = 0;
    s32 tmp = 0;

    r8u_call_00190fd4(self);
    GT_STORE_P(self->f_0 , r8u_data_004c8840);
    GT_STORE_P(self->f_38 , r8u_data_004c8a9c);
    r8u_call_00257ab8((void *)(((u32 *)self)+ 0x4b),r8u_data_004f2ed8);
    r8u_call_00180824((void *)(((u32 *)self)+ 0x4c));
    self->f_220 = 0;
    ptr = (void *)(((u32 *)self)+ 0x8a);
    self->f_224 = 0;
    tmp = 0x80;
    do {
        tmp = tmp + -1;
        GT_STORE_P(ptr->f_0 , r8u_data_00570fdc);
        ptr = (void *)(((u32 *)ptr)+ 1);
    }  while (tmp != 0);
    self->f_4a8 = 0;
    self->f_4ac = 0;
    self->f_4b0 = 0;
    self->f_4b4 = 1;
    self->f_4b8 = 0;
    self->f_4bc = 0;
    self->f_4c0 = 0;
    self->f_1f4 = 1;
    self->f_168 = 0;
    self->f_16c = 0;
    self->f_166 = 1;
    self->f_120 = 1;
    self->f_e0 = self->f_e0 | 0x40000;
    return;
}