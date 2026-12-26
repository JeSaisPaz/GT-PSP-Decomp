/* GT PSP EBOOT 0x0019efcc - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_call_00257c20(u32 p0, u32 p1);
extern void r8u_call_00358078(u32 p0, u32 p1);

void r8u_fn_0019efcc(s32 value, u32 value2)
{
    s32 tmp2 = 0;

    tmp2 = r8u_call_00257c20(0xc,4);
    if (tmp2 != -8) {
        ((R8uV0019efcc_0 *) gt_ptr_from_u32(tmp2))->f_8 = value2;
    }
    r8u_call_00358078(tmp2,value + 0x13c);
    return;
}