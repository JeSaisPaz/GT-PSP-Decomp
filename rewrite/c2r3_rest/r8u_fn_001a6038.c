/* GT PSP EBOOT 0x001a6038 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void * r8u_call_001a4b98(u32 p0);
extern u32 r8u_call_001a4c70(u32 p0);
extern void * r8u_call_001a4c94(u32 p0);

u32 r8u_fn_001a6038(u32 value, R8uV001a6038_0 * other)
{
    s32 tmp = 0;
    R8uV001a6038_0 * ptr = 0;
    R8uV001a6038_0 * ptr2 = 0;
    u32 tmp2 = 0;
    float tmp3 = 0;
    float tmp4 = 0;
    float tmp5 = 0;
    float tmp6 = 0;
    float tmp7 = 0;
    float tmp8 = 0;
    float tmp9 = 0;
    float ptr3[4];

    tmp = r8u_call_001a4c70(value);
    if (tmp == 0) {
        ptr = (void *)r8u_call_001a4b98(value);
        tmp2 = 1;
        if (ptr != other) {
            tmp3 = ptr->f_0;
            tmp5 = ptr->f_4;
            tmp4 = ptr->f_8;
            other->f_c = ptr->f_c;
            other->f_0 = tmp3;
            other->f_4 = tmp5;
            other->f_8 = tmp4;
        }
    }  else {
        ptr = (void *)r8u_call_001a4c94(value);
        ptr2 = (void *)r8u_call_001a4b98(value);
        tmp4 = ptr2->f_0;
        tmp5 = ptr->f_0;
        tmp3 = tmp4;
        if (tmp4 <= tmp5) {
            tmp3 = tmp5;
        }
        tmp8 = ptr2->f_4;
        tmp7 = ptr->f_4;
        tmp9 = tmp8;
        if (tmp8 <= tmp7) {
            tmp9 = tmp7;
        }
        tmp6 = tmp5 + ptr->f_8;
        if (tmp4 + ptr2->f_8 <= tmp5 + ptr->f_8) {
            tmp6 = tmp4 + ptr2->f_8;
        }
        tmp7 = tmp7 + ptr->f_c;
        tmp6 = tmp6 - tmp3;
        if (tmp8 + ptr2->f_c <= tmp7) {
            tmp7 = tmp8 + ptr2->f_c;
        }
        tmp7 = tmp7 - tmp9;
        if ((tmp6 <= 0.0f) || (tmp7 <= 0.0f)) {
            tmp7 = 0.0f;
            tmp6 = 0.0f;
        }
        if (other != (void *)ptr3) {
            other->f_0 = tmp3;
            other->f_4 = tmp9;
            other->f_8 = tmp6;
            other->f_c = tmp7;
        }
        tmp2 = 0;
        if ((0.0f < other->f_8) && (tmp2 = 1, other->f_c <= 0.0f)) {
            tmp2 = 0;
        }
    }
    return tmp2;
}