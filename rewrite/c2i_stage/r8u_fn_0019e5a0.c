/* GT PSP EBOOT 0x0019e5a0 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_call_001633f4(void * p0);
extern u32 r8u_call_00164a38(u32 p0);
extern u32 r8u_call_001fc448(void * p0, u32 p1);
extern void r8u_call_001fdb7c(void * p0, u32 p1, u32 p2);
extern void r8u_call_001fdc30(void * p0, u32 p1);
extern void r8u_call_00212ea4(void * p0);
extern void r8u_call_00212eb8(void * p0, void * p1);
extern void r8u_call_00213104(void * p0, u32 p1);

void r8u_fn_0019e5a0(R8uV0019e5a0_0 * value, u32 value2)
{
    s32 tmp = 0;
    s32 tmp2 = 0;
    u8 ptr[16];

    tmp = r8u_call_001633f4(value);
    if (tmp == 0) {
        r8u_call_001fdc30(value,value2);
    }  else {
        r8u_call_00212ea4(ptr);
        r8u_call_00212eb8(ptr,value);
        for (tmp = value->f_f4;
        tmp != 0;
        tmp = r8u_call_00164a38(tmp)) {
            tmp2 = r8u_call_001fc448(value,tmp);
            if (tmp2 != 0) {
                r8u_call_00213104(ptr,tmp);
            }
            r8u_call_001fdb7c(value,value2,tmp);
        }
    }
    return;
}