/* GT PSP EBOOT 0x00198558 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_call_001b5e60(void);
extern void r8u_call_00257930(u32 p0);
extern void r8u_call_00257a08(u32 p0);
extern u32 r8u_call_0035c804(void * p0, u32 p1);
extern void r8u_call_0038142c(void * p0, void * p1);
extern void r8u_call_00381eb8(void * p0, void * p1, void * p2);
extern void r8u_call_0038450c(void * p0, void * p1, void * p2);
extern void r8u_call_00386004(void * p0, void * p1, void * p2);
extern u8 r8u_data_004a082c[];
extern u8 r8u_data_004f2f14[];
extern u8 r8u_data_004f2f24[];
extern u8 r8u_data_00570fd0[];
extern u8 r8u_fnaddr_00198d50[];
extern u8 r8u_fnaddr_00198e20[];

void r8u_fn_00198558(R8uV00198558_0 * self)
{
    s32 tmp = 0;
    u8 * ptr = 0;
    u8 tmp2 = 0;
    u8 ptr2[3];
    GT_PTR32(void) ptr3[3];

    ptr = GT_LOAD_P(void, GT_LOAD_P(R8uV00198558_1, self->f_0)->f_108);
    r8u_call_00381eb8(ptr3,r8u_data_004a082c,ptr2);
    r8u_vcfn_00198558_1(ptr, self, ptr3);
    if (((void *)(GT_LOAD_P(void, ptr3[0]) + -0xc) != (void *)r8u_data_00570fd0) && (tmp = r8u_call_0035c804(GT_LOAD_P(void, ptr3[0]) + -4,0xffffffff), tmp < 1)) {
        r8u_call_0038142c((void *)(GT_LOAD_P(void, ptr3[0]) + -0xc),&tmp2);
    }
    tmp = r8u_call_001b5e60();
    if (tmp != 0) {
        r8u_call_00257a08(tmp);
    }
    if (self->f_38 != 0) {
        r8u_call_00257930(self->f_38);
    }
    self->f_38 = tmp;
    r8u_call_0038450c(self,r8u_data_004f2f14,r8u_fnaddr_00198d50);
    r8u_call_00386004(self,r8u_data_004f2f24,r8u_fnaddr_00198e20);
    return;
}