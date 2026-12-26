/* GT PSP EBOOT 0x001a960c - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void * r8u_call_001a4b98(u32 p0);
extern u32 r8u_call_001a4c70(u32 p0);
extern void * r8u_call_001a4c94(u32 p0);

u32 r8u_fn_001a960c(u32 value)
{
    s32 tmp = 0;
    R8uV001a960c_0 * ptr = 0;
    R8uV001a960c_0 * ptr2 = 0;
    u32 tmp2 = 0;
    float tmp3 = 0;
    float tmp4 = 0;
    float tmp5 = 0;
    float tmp6 = 0;
    float tmp7 = 0;
    float tmp8 = 0;
    float tmp9 = 0;

    tmp = r8u_call_001a4c70(value);
    tmp2 = 1;
    if (tmp != 0) {
        ptr = (void *)r8u_call_001a4c94(value);
        ptr2 = (void *)r8u_call_001a4b98(value);
        tmp3 = ptr2->f_0;
        tmp4 = ptr->f_0;
        tmp9 = tmp3;
        if (tmp3 <= tmp4) {
            tmp9 = tmp4;
        }
        tmp7 = ptr2->f_4;
        tmp6 = ptr->f_4;
        tmp8 = tmp7;
        if (tmp7 <= tmp6) {
            tmp8 = tmp6;
        }
        tmp5 = tmp4 + ptr->f_8;
        if (tmp3 + ptr2->f_8 <= tmp4 + ptr->f_8) {
            tmp5 = tmp3 + ptr2->f_8;
        }
        tmp6 = tmp6 + ptr->f_c;
        if (tmp7 + ptr2->f_c <= tmp6) {
            tmp6 = tmp7 + ptr2->f_c;
        }
        if ((tmp5 - tmp9 <= 0.0f) || (tmp2 = 1, tmp6 - tmp8 <= 0.0f)) {
            tmp2 = 0;
        }
    }
    return tmp2;
}