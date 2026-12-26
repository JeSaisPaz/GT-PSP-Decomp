/* GT PSP EBOOT 0x00191064 - translated from EBOOT decompilation */
#include "c2r3_rest.h"
#include "../include/gt_fpu.h"

extern u32 r8u_call_00190810(u32 p0);
extern u32 r8u_call_001908a8(u32 p0);
extern void r8u_call_0020a918(float p0, float p1, float p2, float p3, u32 p4);

void r8u_fn_00191064(float value_float, float value2_float, float value3_float, float value4_float, R8uV00191064_0 * value5)
{
    s32 tmp = 0;

    if (value5->f_120 == 0) {
        tmp = r8u_call_00190810(gt_u32_from_ptr(value5));
    }  else {
        tmp = r8u_call_001908a8(gt_u32_from_ptr(value5));
    }
    if (tmp == 0) {
        return;
    }
    r8u_call_0020a918(value_float,value2_float,value3_float,value4_float,tmp);
    return;
}