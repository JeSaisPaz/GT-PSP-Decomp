/* GT PSP EBOOT 0x0019f130 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void r8u_call_003304e0(void * p0);
extern void r8u_call_0033057c(void * p0);
extern u8 r8u_data_004f0950[];

void * r8u_fn_0019f130(R8uV0019f130_1 * value)
{
    R8uV0019f130_0 * tmp = 0;

    r8u_call_003304e0(r8u_data_004f0950);
    tmp = GT_LOAD_P(R8uV0019f130_0, value->f_144);
    if ((tmp == 0) || (tmp->f_4 == 0)) {
        tmp = 0;
    }
    r8u_call_0033057c(r8u_data_004f0950);
    return tmp;
}