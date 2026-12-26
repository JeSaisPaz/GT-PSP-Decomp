/* GT PSP EBOOT 0x00198900 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001b5ea4(void * p0, u32 p1);
extern void r8u_call_00257a08(u32 p0);
extern void r8u_call_00257a78(void * p0, u32 p1);
extern u8 r8u_data_004b8ab0[];

void r8u_fn_00198900(R8uV00198900_0 * self, u32 value2, s32 value3, u32 value4, u32 value5)
{
    r8u_call_001b5ea4(self, value2);
    GT_STORE_P(self->f_0 , r8u_data_004b8ab0);
    self->f_20 = value3;
    if (value3 != 0) {
        r8u_call_00257a08(value3);
    }
    r8u_call_00257a78((void *)(((u32 *)self)+ 9),value4);
    r8u_call_00257a78((void *)(((u32 *)self)+ 10),value5);
    return;
}