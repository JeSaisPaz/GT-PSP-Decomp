/* GT PSP EBOOT 0x001860cc - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void r8u_call_001c82c4(u32 p0, void * p1);
extern void r8u_call_00257b7c(void * p0);
extern u32 r8u_call_0035c804(void * p0, u32 p1);
extern void r8u_call_0038142c(void * p0, void * p1);
extern void r8u_call_00381eb8(void * p0, u32 p1, void * p2);
extern u8 r8u_data_0049f9b4[];
extern u8 r8u_data_00570fd0[];

u32 r8u_fn_001860cc(R8uV001860cc_0 * value, u32 value2)
{
    s32 tmp = 0;
    u8 tmp2 = 0;
    u8 ptr[3];
    GT_PTR32(void) ptr2[3];

    value->f_19c = 0;
    tmp = value->f_1e0;
    if (tmp == 0) {
        r8u_call_00257b7c(r8u_data_0049f9b4);
    }
    r8u_call_00381eb8(ptr2,value2,ptr);
    r8u_call_001c82c4(tmp,ptr2);
    if (((void *)(GT_LOAD_P(void, ptr2[0]) + -0xc) != (void *)r8u_data_00570fd0) && (tmp = r8u_call_0035c804(GT_LOAD_P(void, ptr2[0]) + -4,0xffffffff), tmp < 1)) {
        r8u_call_0038142c((void *)(GT_LOAD_P(void, ptr2[0]) + -0xc),&tmp2);
    }
    value->f_1b4 = 1;
    return 1;
}