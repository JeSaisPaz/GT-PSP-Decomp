/* GT PSP EBOOT 0x001a5570 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void r8u_call_003304e0(void * p0);
extern void r8u_call_0033057c(void * p0);
extern void r8u_call_003f4b64(void * p0);
extern u8 r8u_data_004f09dc[];

void r8u_fn_001a5570(R8uV001a5570_1 * value)
{
    void * tmp = 0;

    tmp = (void *)(((u8 *)value)+ 0x178);
    r8u_call_003304e0(r8u_data_004f09dc);
    if (GT_LOAD_P(void, value->f_178) != tmp) {
        r8u_call_003f4b64(tmp);
        GT_STORE_P(value->f_178 , tmp);
        GT_STORE_P(value->f_17c , tmp);
    }
    r8u_call_0033057c(r8u_data_004f09dc);
    return;
}