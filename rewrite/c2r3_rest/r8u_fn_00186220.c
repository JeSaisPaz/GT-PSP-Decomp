/* GT PSP EBOOT 0x00186220 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_call_00164668(u32 p0, u32 p1, void * p2);
extern void r8u_call_0018552c(void * p0, void * p1);
extern void r8u_call_001860cc(void * p0, u32 p1);
extern u32 r8u_call_001b94dc(void * p0);
extern u32 r8u_call_001c7f68(u32 p0);
extern void r8u_call_001c7fdc(u32 p0, void * p1);
extern void r8u_call_00257b7c(void * p0);
extern u8 r8u_data_0049f9b4[];

void r8u_fn_00186220(R8uV00186220_0 * value, R8uV00186220_1 * other)
{
    u32 tmp = 0;
    u32 tmp2 = 0;
    s32 tmp3 = 0;

    tmp3 = value->f_1e0;
    if (tmp3 == 0) {
        r8u_call_00257b7c(r8u_data_0049f9b4);
    }
    r8u_call_001c7fdc(tmp3,other);
    if (*(s32 *)(void *)((u8 *)(GT_LOAD_P(void, other->f_0)) - 12) == 0) {
        return;
    }
    tmp = r8u_call_001b94dc(value);
    tmp3 = value->f_1e0;
    if (tmp3 == 0) {
        r8u_call_00257b7c(r8u_data_0049f9b4);
    }
    tmp2 = r8u_call_001c7f68(tmp3);
    tmp3 = r8u_call_00164668(tmp,tmp2,other);
    if (tmp3 == 0) {
        r8u_call_0018552c(value,other);
        return;
    }
    r8u_call_001860cc(value,tmp3);
    return;
}