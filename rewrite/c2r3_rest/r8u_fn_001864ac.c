/* GT PSP EBOOT 0x001864ac - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001670e4(void * p0, void * p1);
extern u32 r8u_call_0018544c(void * p0, void * p1);
extern u32 r8u_call_0035c804(void * p0, u32 p1);
extern void r8u_call_0038142c(void * p0, void * p1);
extern s64 sceKernelGetSystemTimeWide(void);
extern u8 r8u_data_00570fd0[];

void r8u_fn_001864ac(R8uV001864ac_0 * value, u8 * other)
{
    s32 tmp = 0;
    u64 tmp2 = 0;
    u8 ptr[4];
    GT_PTR32(void) ptr2[3];

    r8u_call_001670e4(value, other);
    value->f_1f0 = 0x3f800000;
    value->f_1ec = 0x3f800000;
    value->f_1b4 = 1;
    tmp2 = sceKernelGetSystemTimeWide();
    value->f_1c8 = tmp2;
    r8u_call_0018544c(ptr2,value);
    if (*(s32 *)(void *)((u8 *)GT_LOAD_P(void, ptr2[0]) - 0xc) == 0) {
        value->f_1e8 = 3;
    }
    if (((void *)(GT_LOAD_P(void, ptr2[0]) + -0xc) != (void *)r8u_data_00570fd0) && (tmp = r8u_call_0035c804(GT_LOAD_P(void, ptr2[0]) + -4,0xffffffff), tmp < 1)) {
        r8u_call_0038142c((void *)(GT_LOAD_P(void, ptr2[0]) + -0xc),ptr);
    }
    return;
}