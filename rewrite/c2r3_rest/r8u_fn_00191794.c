/* GT PSP EBOOT 0x00191794 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_call_00190488(void);
extern void r8u_call_00257930(u32 p0);
extern void r8u_call_00257a08(u32 p0);
extern u32 r8u_call_0035c804(void * p0, u32 p1);
extern void r8u_call_0038142c(void * p0, void * p1);
extern void r8u_call_00381eb8(void * p0, void * p1, void * p2);
extern void r8u_call_003838e8(void * p0, void * p1, void * p2, void * p3);
extern u8 r8u_data_004a023c[];
extern u8 r8u_data_004a0294[];
extern u8 r8u_data_004a02a4[];
extern u8 r8u_data_00570fd0[];
extern u8 r8u_fnaddr_001914a0[];
extern u8 r8u_fnaddr_001915d4[];

void r8u_fn_00191794(R8uV00191794_0 * self)
{
    s32 tmp = 0;
    u8 * ptr = 0;
    u8 tmp2 = 0;
    u8 ptr2[3];
    GT_PTR32(void) ptr3[3];

    ptr = GT_LOAD_P(void, GT_LOAD_P(R8uV00191794_1, self->f_0)->f_108);
    r8u_call_00381eb8(ptr3,r8u_data_004a0294,ptr2);
    r8u_vcfn_00191794_1(ptr, self, ptr3);
    if (((void *)(GT_LOAD_P(void, ptr3[0]) + -0xc) != (void *)r8u_data_00570fd0) && (tmp = r8u_call_0035c804(GT_LOAD_P(void, ptr3[0]) + -4,0xffffffff), tmp < 1)) {
        r8u_call_0038142c((void *)(GT_LOAD_P(void, ptr3[0]) + -0xc),&tmp2);
    }
    tmp = r8u_call_00190488();
    if (tmp != 0) {
        r8u_call_00257a08(tmp);
    }
    if (self->f_38 != 0) {
        r8u_call_00257930(self->f_38);
    }
    self->f_38 = tmp;
    r8u_call_003838e8(self,r8u_data_004a02a4,r8u_fnaddr_001915d4, r8u_fnaddr_001915d4);
    r8u_call_003838e8(self,r8u_data_004a023c,r8u_fnaddr_001914a0,r8u_fnaddr_001914a0) ;
    return;
}