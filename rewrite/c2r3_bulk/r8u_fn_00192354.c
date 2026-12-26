/* GT PSP EBOOT 0x00192354 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"
#include "../include/gt_fpu.h"

extern void r8u_call_003304e0(void * p0);
extern u32 r8u_call_0033057c(void * p0);
extern u8 r8u_data_004f0598[];

u32 r8u_fn_00192354(float value_float, R8uV00192354_0 * value2)
{
    u32 value = gt_fpu_bits(value_float);
    r8u_call_003304e0(r8u_data_004f0598);
    value2->f_178 = value;
    return r8u_call_0033057c(r8u_data_004f0598);
}