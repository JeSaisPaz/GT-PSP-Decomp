/* GT PSP EBOOT 0x0018d490 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void r8u_call_00257ab8(void * p0, void * p1);
extern void r8u_call_00257b7c(void * p0);
extern u32 r8u_call_00257c20(u32 p0, u32 p1);
extern void r8u_call_00265b3c(void * p0, void * p1);
extern void r8u_call_00265d68(void * p0);
extern void r8u_call_0027a914(u32 p0, void * p1);
extern void r8u_call_00382fb0(u32 p0, void * p1, void * p2);
extern u8 r8u_data_0049ff0c[];
extern u8 r8u_data_0049ff18[];
extern u8 r8u_data_0049ff20[];
extern u8 r8u_data_0049ff28[];
extern u8 r8u_data_0049ff2c[];
extern u8 r8u_data_0049ff34[];
extern u8 r8u_data_0049ff44[];
extern u8 r8u_fnaddr_0020de08[];
extern u8 r8u_fnaddr_0020de10[];
extern u8 r8u_fnaddr_0020de18[];
extern u8 r8u_fnaddr_0020de20[];
extern u8 r8u_fnaddr_0020de28[];

void * r8u_fn_0018d490(R8uV0018d490_0 * self)
{
    u32 tmp = 0;
    s32 tmp2 = 0;
    u8 ptr[4];
    u32 ptr2[3];

    r8u_call_00265b3c(ptr,r8u_data_0049ff0c);
    tmp = r8u_call_00257c20(0x38,4);
    r8u_call_0027a914(tmp,ptr);
    ptr2[0] = tmp;
    r8u_call_00257ab8(self,ptr2);
    r8u_call_00265d68(ptr);
    tmp2 = self->f_0;
    if (tmp2 == 0) {
        r8u_call_00257b7c(r8u_data_0049ff18);
    }
    r8u_call_00382fb0(tmp2,r8u_data_0049ff20,r8u_fnaddr_0020de08);
    tmp2 = self->f_0;
    if (tmp2 == 0) {
        r8u_call_00257b7c(r8u_data_0049ff18);
    }
    r8u_call_00382fb0(tmp2,r8u_data_0049ff28,r8u_fnaddr_0020de10);
    tmp2 = self->f_0;
    if (tmp2 == 0) {
        r8u_call_00257b7c(r8u_data_0049ff18);
    }
    r8u_call_00382fb0(tmp2,r8u_data_0049ff2c,r8u_fnaddr_0020de18);
    tmp2 = self->f_0;
    if (tmp2 == 0) {
        r8u_call_00257b7c(r8u_data_0049ff18);
    }
    r8u_call_00382fb0(tmp2,r8u_data_0049ff34,r8u_fnaddr_0020de20);
    tmp2 = self->f_0;
    if (tmp2 == 0) {
        r8u_call_00257b7c(r8u_data_0049ff18);
    }
    r8u_call_00382fb0(tmp2,r8u_data_0049ff44,r8u_fnaddr_0020de28);
    return self;
}