/* GT PSP EBOOT 0x0018f4ec - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_call_00164a38(u32 p0);
extern u32 r8u_call_00164de4(void * p0);
extern u32 r8u_call_001fc448(void * p0, u32 p1);
extern void r8u_call_001fcab0(void * p0, void * p1);
extern void r8u_call_00212cfc(void * p0);
extern void r8u_call_00212d08(void * p0, u32 p1);
extern void r8u_call_00212dc0(void * p0, void * p1);
extern void r8u_call_00213b68(float p0, float p1, void * p2, void * p3);
extern void r8u_call_00213bd0(void * p0, void * p1);
extern void r8u_call_00213d7c(void * p0, u32 p1);
extern void r8u_call_00213f08(void * p0, void * p1);

void r8u_fn_0018f4ec(R8uV0018f4ec_0 * value, u8 * other)
{
    s32 tmp = 0;
    s32 tmp2 = 0;
    float limit[2] = { 0 };
    float bounds[4] = { 0 };

    r8u_call_001fcab0(value, other);
    tmp = r8u_call_00164de4(value);
    if (tmp != 0) {
        r8u_call_00213bd0(bounds,(void *)(((u8 *)value)+ 0x120));
        r8u_call_00212cfc(limit);
        for (tmp = value->f_f4;
        tmp != 0;
        tmp = r8u_call_00164a38(tmp)) {
            tmp2 = r8u_call_001fc448(value,tmp);
            if (tmp2 != 0) {
                if (((tmp == value->f_138) || (tmp == value->f_13c)) || (tmp == value->f_140)) {
                    r8u_call_00213d7c(bounds,tmp);
                }  else {
                    r8u_call_00212d08(limit,tmp);
                }
            }
        }
        r8u_call_00213f08(bounds,value);
        r8u_call_00212dc0(limit,value);
        if (bounds[1] <= limit[0]) {
            bounds[1] = limit[0];
        }
        if (bounds[2] <= limit[1]) {
            bounds[2] = limit[1];
        }
        r8u_call_00213b68(bounds[1],bounds[2],bounds,value);
    }
    return;
}