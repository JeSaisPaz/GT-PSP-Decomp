/* GT PSP EBOOT 0x0019efcc - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void * r8u_call_00257c20(u32 p0, u32 p1);
extern void r8u_call_00358078(void * p0, u32 p1);

void r8u_fn_0019efcc(s32 value, u32 value2)
{
    R8uV0019efcc_0 * tmp = 0;

    tmp = r8u_call_00257c20(0xc,4);
    if (r8u_ptr_word(tmp) != 0xfffffff8u) {
        tmp->f_8 = value2;
    }
    r8u_call_00358078(tmp,value + 0x13c);
    return;
}