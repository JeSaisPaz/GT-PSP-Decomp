/* GT PSP EBOOT 0x00192308 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"
#include "../include/gt_fpu.h"

extern void r8u_call_003304e0(void * p0);
extern void r8u_call_0033057c(void * p0);
extern u8 r8u_data_004f0598[];

float r8u_fn_00192308(R8uV00192308_0 * value)
{
    u32 tmp = 0;

    r8u_call_003304e0(r8u_data_004f0598);
    tmp = value->f_178;
    r8u_call_0033057c(r8u_data_004f0598);
    return gt_fpu_from_bits(tmp);
}