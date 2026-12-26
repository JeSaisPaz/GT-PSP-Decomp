/* GT PSP EBOOT 0x001a695c - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void r8u_call_003304e0(void * p0);
extern void r8u_call_0033057c(void * p0);
extern u8 r8u_data_004f0a2c[];

void r8u_fn_001a695c(R8uV001a695c_0 * value, R8uV001a695c_1 * other, R8uV001a695c_1 * third)
{
    r8u_call_003304e0(r8u_data_004f0a2c);
    other->f_0 = value->f_e4;
    third->f_0 = value->f_e8;
    r8u_call_0033057c(r8u_data_004f0a2c);
    return;
}