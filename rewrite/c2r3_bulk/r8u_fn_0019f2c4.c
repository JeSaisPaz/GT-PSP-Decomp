/* GT PSP EBOOT 0x0019f2c4 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern u32 r8u_call_001c277c(u32 p0, void * p1);
extern void r8u_call_001c5c34(void * p0);
extern u32 r8u_call_001ecb0c(u32 p0, u32 p1);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257b7c(void * p0);
extern u8 r8u_data_004a0d1c[];

u32 r8u_fn_0019f2c4(R8uV0019f2c4_0 * value, R8uV0019f2c4_1 * other)
{
    s32 tmp = 0;
    u32 tmp2 = 0;
    s32 ptr[4];

    if ((value->f_150 != 0) && (tmp = r8u_call_001ecb0c(value->f_150,other->f_0), tmp != 0)) {
        return 1;
    }
    r8u_call_001c5c34(ptr);
    if (ptr[0] == 0) {
        r8u_call_00257b7c(r8u_data_004a0d1c);
    }
    tmp2 = r8u_call_001c277c(ptr[0],other);
    r8u_call_002579ec(ptr);
    return tmp2;
}