/* GT PSP EBOOT 0x0019f01c - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_00165380(void * p0, u32 p1);
extern void r8u_call_00257930(void * p0);
extern void r8u_call_00257a08(void * p0);
extern void r8u_call_003304e0(void * p0);
extern void r8u_call_0033057c(void * p0);
extern u8 r8u_data_004f0950[];

void r8u_fn_0019f01c(R8uV0019f01c_1 * value, void * value2)
{
    R8uV0019f01c_0 * tmp = 0;
    void * tmp2 = 0;
    R8uV0019f01c_3 * ptr = 0;

    r8u_call_003304e0(r8u_data_004f0950);
    ptr = (void *)((void *)(((u8 *)value)+ 0x144));
    if (((GT_LOAD_P(R8uV0019f01c_0, value->f_144) != 0) && (GT_LOAD_P(R8uV0019f01c_0, value->f_144)->f_4 != 0)) && (tmp = GT_LOAD_P(void, ptr->f_0), tmp != 0)) {
        tmp2 = 0;
        if (tmp->f_4 != 0) {
            tmp2 = tmp;
        }
        r8u_call_00165380(tmp2,0);
    }
    if (value2 != 0) {
        r8u_call_00165380(value2,1);
        r8u_call_00257a08(value2);
    }
    if (GT_LOAD_P(void, ptr->f_0) == 0) {
        GT_STORE_P(ptr->f_0 , value2);
    }  else {
        r8u_call_00257930(GT_LOAD_P(R8uV0019f01c_0, value->f_144));
        GT_STORE_P(ptr->f_0 , value2);
    }
    r8u_call_0033057c(r8u_data_004f0950);
    return;
}