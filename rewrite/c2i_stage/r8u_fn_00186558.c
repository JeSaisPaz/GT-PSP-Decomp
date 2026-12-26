/* GT PSP EBOOT 0x00186558 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001696a4(void * p0, void * p1);
extern void r8u_call_001860cc(void * p0, void * p1);
extern u32 r8u_call_0035c804(void * p0, u32 p1);
extern void r8u_call_0038142c(void * p0, void * p1);
extern void r8u_call_003eaf60(void * p0, void * p1);
extern u8 r8u_data_004880c4[];
extern u8 r8u_data_00570fd0[];
extern u8 r8u_data_00570fdc[];

void r8u_fn_00186558(R8uV00186558_0 * value, u8 * other)
{
    s32 tmp = 0;
    u32 * ptr = 0;
    u8 ptr2[4];
    GT_PTR32(unsigned char) ptr3[3];

    r8u_call_001696a4(value, other);
    GT_STORE_P(ptr3[0], r8u_data_00570fdc);
    r8u_call_003eaf60(ptr3,(void *)(((u8 *)value)+ 500));
    ptr = (void *)(GT_LOAD_P(u8, ptr3[0]) + -0xc);
    if ((ptr != (void *)r8u_data_00570fd0) && (tmp = r8u_call_0035c804(GT_LOAD_P(u8, ptr3[0]) + -4,0xffffffff), tmp < 1)) {
        r8u_call_0038142c(ptr,ptr2);
    }
    if (value->f_1e8 == '\x03') {
        r8u_call_001860cc(value,r8u_data_004880c4);
    }
    return;
}