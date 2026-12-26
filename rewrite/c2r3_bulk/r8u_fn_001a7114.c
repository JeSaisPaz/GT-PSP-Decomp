/* GT PSP EBOOT 0x001a7114 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void r8u_call_003304e0(void * p0);
extern u32 r8u_call_0033057c(void * p0);
extern u8 r8u_data_004f0acc[];

u32 r8u_fn_001a7114(R8uV001a7114_1 * value, R8uV001a7114_0 * value2)
{
    R8uV001a7114_0 * tmp = 0;

    r8u_call_003304e0(r8u_data_004f0acc);
    tmp = GT_LOAD_P(R8uV001a7114_0, value->f_c4);
    if (tmp != 0) {
        tmp->f_e0 =( tmp->f_e0) & 0xfff7ffff;
    }
    GT_STORE_P(value->f_c4 , value2);
    if (value2 != 0) {
        value2->f_e0 =( value2->f_e0) & 0xffffbfff;
        GT_LOAD_P(R8uV001a7114_0, value->f_c4)->f_e0 = GT_LOAD_P(R8uV001a7114_0, value->f_c4)->f_e0 | 0x80000;
    }
    return r8u_call_0033057c(r8u_data_004f0acc);
}