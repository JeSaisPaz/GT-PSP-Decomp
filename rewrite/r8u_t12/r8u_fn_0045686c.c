/* GT PSP EBOOT 0x0045686c - translated from EBOOT decompilation */
#include "r8u_t12.h"

extern void * r8u_call_00331fd8(u32 p0, void * p1);
extern void r8u_call_0035db90(void * p0, u32 p1, u32 p2);
extern void r8u_call_0035dbc8(void * p0);
extern void r8u_call_0036075c(void * p0, u32 p1);
extern u8 r8u_data_004b17e4[];
extern u8 r8u_data_004b17e8[];
extern u8 r8u_data_004d7a68[];

void r8u_fn_0045686c(R8uV0045686c_1 * self, u32 value2, u32 value3)
{
    void * tmp;

    r8u_call_0036075c(self,value3);
    GT_STORE_P(self->f_0 , r8u_data_004d7a68);
    tmp = r8u_call_00331fd8(value2,r8u_data_004b17e4);
    if ((tmp == 0) || (tmp = r8u_call_00331fd8(value2,r8u_data_004b17e8), tmp == 0)) {
        return;
    }
    r8u_call_0035dbc8((void *)(((u32 *)self)+ 2));
    r8u_call_0035db90((void *)(((u32 *)self)+ 2),value2,0);
    return;
}