/* GT PSP EBOOT 0x00186428 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_call_0018544c(void * p0, void * p1);
extern void r8u_call_001b65f8(void * p0);
extern u32 r8u_call_0035c804(void * p0, u32 p1);
extern void r8u_call_0038142c(void * p0, void * p1);
extern u8 r8u_data_00570fd0[];

void r8u_fn_00186428(R8uV00186428_0 * value)
{
    s32 tmp = 0;
    u8 ptr[4];
    GT_PTR32(void) ptr2[3];

    r8u_call_001b65f8(value);
    r8u_call_0018544c(ptr2,value);
    if (*(s32 *)(void *)((u8 *)GT_LOAD_P(void, ptr2[0]) - 0xc) == 0) {
        value->f_1e8 = 2;
    }
    if (((void *)(GT_LOAD_P(void, ptr2[0]) + -0xc) != (void *)r8u_data_00570fd0) && (tmp = r8u_call_0035c804(GT_LOAD_P(void, ptr2[0]) + -4,0xffffffff), tmp < 1)) {
        r8u_call_0038142c((void *)(GT_LOAD_P(void, ptr2[0]) + -0xc),ptr);
    }
    return;
}