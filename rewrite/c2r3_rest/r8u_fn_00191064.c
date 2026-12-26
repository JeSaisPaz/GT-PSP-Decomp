/* GT PSP EBOOT 0x00191064 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_call_00190810(void *p0);
extern u32 r8u_call_001908a8(void *p0);
extern void r8u_call_0020a918(float p0, float p1, float p2, float p3, u32 p4);

void r8u_fn_00191064(float value, float value2, float value3, float value4, R8uV00191064_0 * value5)
{
    s32 tmp = 0;

    if (value5->f_120 == 0) {
        tmp = r8u_call_00190810(value5);
    }  else {
        tmp = r8u_call_001908a8(value5);
    }
    if (tmp == 0) {
        return;
    }
    r8u_call_0020a918(value,value2,value3,value4,tmp);
    return;
}