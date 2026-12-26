/* GT PSP EBOOT 0x001959cc - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void r8u_call_003304e0(void * p0);
extern void r8u_call_0033057c(void * p0);
extern u8 r8u_data_004f05fc[];

void * r8u_fn_001959cc(R8uV001959cc_1 * value)
{
    R8uV001959cc_0 * tmp = 0;

    r8u_call_003304e0(r8u_data_004f05fc);
    tmp = GT_LOAD_P(R8uV001959cc_0, value->f_138);
    if ((tmp == 0) || (tmp->f_4 == 0)) {
        tmp = 0;
    }
    r8u_call_0033057c(r8u_data_004f05fc);
    return tmp;
}