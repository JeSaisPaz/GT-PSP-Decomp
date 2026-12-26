/* GT PSP EBOOT 0x001ab5e8 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern u32 r8u_call_001a8bb4(void * p0, void * p1);
extern void r8u_call_001ab334(void * p0, void * p1);
extern void r8u_call_003304e0(void * p0);
extern u32 r8u_call_0033057c(void * p0);
extern u32 r8u_call_0035c804(void * p0, u32 p1);
extern void r8u_call_0038142c(void * p0, void * p1);
extern u8 r8u_data_004f0acc[];
extern u8 r8u_data_00570fd0[];

u32 r8u_fn_001ab5e8(R8uV001ab5e8_0 * value, u32 value2_word)
{
    u8 value2 = (u8) value2_word;
    s32 tmp = 0;
    u8 ptr[4];
    GT_PTR32(void) ptr2[3];

    r8u_call_003304e0(r8u_data_004f0acc);
    if ((value2 != '\0') && (value->f_fc == '\0')) {
        value->f_fd = 0;
    }
    value->f_fc = value2;
    r8u_call_001a8bb4(ptr2,value);
    r8u_call_001ab334(value,ptr2);
    if (((void *)(GT_LOAD_P(void, ptr2[0]) + -0xc) != (void *)r8u_data_00570fd0) && (tmp = r8u_call_0035c804(GT_LOAD_P(void, ptr2[0]) + -4,0xffffffff), tmp < 1)) {
        r8u_call_0038142c((void *)(GT_LOAD_P(void, ptr2[0]) + -0xc),ptr);
    }
    return r8u_call_0033057c(r8u_data_004f0acc);
}