/* GT PSP EBOOT 0x0019e6ac - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_call_00164a38(u32 p0);
extern u32 r8u_call_00164de4(void * p0);
extern u32 r8u_call_001fc448(void * p0, u32 p1);
extern void r8u_call_001fcab0(void * p0, void * p1);
extern void r8u_call_00212cfc(void * p0);
extern void r8u_call_00212d08(void * p0, u32 p1);
extern void r8u_call_00212dc0(void * p0, void * p1);
extern void r8u_call_00212e88(float p0, float p1, void * p2, void * p3);

void r8u_fn_0019e6ac(R8uV0019e6ac_0 * value, u8 * other)
{
    s32 tmp = 0;
    s32 tmp2 = 0;
    u32 tmp3 = 0;
    u32 tmp4 = 0;

    r8u_call_001fcab0(value, other);
    tmp = r8u_call_00164de4(value);
    if (tmp != 0) {
        r8u_call_00212cfc(&tmp3);
        for (tmp = value->f_f4;
        tmp != 0;
        tmp = r8u_call_00164a38(tmp)) {
            tmp2 = r8u_call_001fc448(value,tmp);
            if (tmp2 != 0) {
                r8u_call_00212d08(&tmp3,tmp);
            }
        }
        r8u_call_00212dc0(&tmp3,value);
        r8u_call_00212e88(gt_fpu_from_bits(tmp3),gt_fpu_from_bits(tmp4),&tmp3,value);
    }
    return;
}