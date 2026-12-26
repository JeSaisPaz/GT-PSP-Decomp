/* GT PSP EBOOT 0x001a94b8 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_call_001a4b20(u32 p0);
extern float r8u_call_001a4b68(u32 p0);
extern float r8u_call_001a4b80(u32 p0);
extern void r8u_call_001a92f8(u32 p0, void * p1);
extern void r8u_call_00346d64(void * p0, u32 p1, void * p2);

void r8u_fn_001a94b8(u32 value)
{
    u32 tmp = 0;
    R8uV001a94b8_0 * ptr = 0;
    s32 tmp2 = 0;
    float tmp3 = 0;
    float tmp4 = 0;
    float tmp5 = 0;
    float tmp6 = 0;
    float tmp7 = 0;
    float tmp8 = 0;
    float tmp9 = 0;
    float ptr2[6];

    tmp2 = 1;
    ptr = (R8uV001a94b8_0 *)ptr2;
    tmp3 = (float)r8u_call_001a4b68(value);
    ptr2[3] = (float)r8u_call_001a4b80(value);
    tmp8 = 0.0f;
    tmp9 = 0.0f;
    ptr2[1] = 0.0f;
    ptr2[4] = 0.0f;
    ptr2[0] = tmp3;
    ptr2[2] = tmp3;
    ptr2[5] = ptr2[3];
    tmp = r8u_call_001a4b20(value);
    r8u_call_00346d64(&tmp8,tmp,&tmp8);
    tmp6 = tmp8;
    tmp7 = tmp9;
    tmp5 = tmp9;
    tmp4 = tmp8;
    do {
        r8u_call_00346d64(ptr,tmp,ptr);
        tmp3 = ptr->f_0;
        tmp2 = tmp2 + 1;
        if (tmp3 < tmp4) {
            tmp4 = tmp3;
        }
        if (tmp6 < tmp3) {
            tmp6 = tmp3;
        }
        tmp3 = ptr->f_4;
        ptr = (void *)(((float *)ptr)+ 2);
        if (tmp3 < tmp5) {
            tmp5 = tmp3;
        }
        if (tmp7 < tmp3) {
            tmp7 = tmp3;
        }
    }  while (tmp2 != 4);
    tmp6 = tmp6 - tmp4;
    tmp7 = tmp7 - tmp5;
    r8u_call_001a92f8(value,&tmp4);
    return;
}