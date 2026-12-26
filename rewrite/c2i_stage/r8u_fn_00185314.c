/* GT PSP EBOOT 0x00185314 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_00162cf0(float p0, float p1, void * p2);
extern u32 r8u_call_00184f1c(void * p0);
extern void r8u_call_00184f24(void * p0, u32 p1);

void r8u_fn_00185314(R8uV00185314_0 * value)
{
    s32 tmp = 0;
    u32 tmp2 = 0;

    tmp = r8u_call_00184f1c(value);
    if (tmp == 0) {
        if (((value->f_e4) & 4) != 0) {
            value->f_1b4 = 1;
        }
        return;
    }
    r8u_call_00184f24(value,0);
    if ((value->f_128 == '\0') && (value->f_126 != '\0')) {
        value->f_1ec = 0;
    }
    if (((u8) value->f_1e9) == '\0') {
        tmp2 = value->f_1ec;
    }  else {
        value->f_1ec = 0;
        value->f_1f0 = 0;
        tmp2 = value->f_1ec;
    }
    r8u_call_00162cf0(gt_fpu_from_bits(tmp2), gt_fpu_from_bits(value->f_1f0), value);
    return;
}