/* GT PSP EBOOT 0x0019d180 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001d4d30(void * p0);
extern void r8u_call_00331254(void * p0, u32 p1, u32 p2);
extern void r8u_call_003e1c0c(void * p0, u32 p1, void * p2);
extern u8 r8u_data_004c73f0[];
extern u8 r8u_data_004c75dc[];

u32 r8u_fn_0019d180(R8uV0019d180_0 * self)
{
    void * tmp = 0;
    u8 ptr[16];

    GT_STORE_P(self->f_0 , r8u_data_004c73f0);
    GT_STORE_P(self->f_38 , r8u_data_004c75dc);
    r8u_call_003e1c0c(GT_LOAD_P(void, self->f_a8),self->f_ac,ptr);
    tmp = GT_LOAD_P(void, self->f_a8);
    if (tmp != 0) {
        r8u_call_00331254(tmp,((self->f_b0 - (s32) r8u_ptr_word(tmp)) >> 3) << 3,4);
    }
    r8u_call_001d4d30(self);
    r8u_call_00331254(self,0xb8,4);
    return 0;
}