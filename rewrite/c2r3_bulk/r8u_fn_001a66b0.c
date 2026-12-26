/* GT PSP EBOOT 0x001a66b0 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void r8u_call_003304e0(void * p0);
extern void r8u_call_0033057c(void * p0);
extern u8 r8u_data_004f0aa4[];

u32 r8u_fn_001a66b0(R8uV001a66b0_0 * value)
{
    u32 tmp = 0;

    r8u_call_003304e0(r8u_data_004f0aa4);
    tmp = 0;
    if (GT_LOAD_P(R8uV001a66b0_1, value->f_30) != GT_LOAD_P(void, value->f_34)) {
        tmp = GT_LOAD_P(R8uV001a66b0_1, value->f_30)->f_0;
    }
    r8u_call_0033057c(r8u_data_004f0aa4);
    return tmp;
}