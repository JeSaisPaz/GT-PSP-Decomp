/* GT PSP EBOOT 0x001a2c20 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ab8(void * p0, void * p1);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_003304e0(void * p0);
extern void r8u_call_0033057c(void * p0);
extern u8 r8u_data_004f0994[];

void r8u_fn_001a2c20(R8uV001a2c20_0 * value, u32 value2)
{
    u32 tmp = 0;
    u32 ptr[3];

    r8u_call_003304e0(r8u_data_004f0994);
    tmp = value2;
    r8u_call_00257ab8(ptr,&tmp);
    if ((void *)((void *)(((u8 *)value)+ 0x14)) != (void *)ptr) {
        r8u_call_00257ad8((void *)((void *)(((u8 *)value)+ 0x14)),ptr[0]);
    }
    r8u_call_002579ec(ptr);
    if (GT_LOAD_P(R8uV001a2c20_1, value->f_14) != 0) {
        GT_LOAD_P(R8uV001a2c20_1, value->f_14)->f_134 = 100;
    }
    r8u_call_0033057c(r8u_data_004f0994);
    return;
}