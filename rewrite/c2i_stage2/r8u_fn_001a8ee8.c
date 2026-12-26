/* GT PSP EBOOT 0x001a8ee8 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_call_00164c84(u32 p0);
extern float r8u_call_001a4b38(void * p0);
extern float r8u_call_001a4b50(void * p0);
extern float r8u_call_001a4b68(void * p0);
extern float r8u_call_001a4b80(void * p0);
extern void * r8u_call_001a4b98(void * p0);
extern u32 r8u_call_001a4c70(void * p0);
extern void * r8u_call_001a4c94(void * p0);
extern void r8u_call_001a695c(void * p0, void * p1, void * p2);
extern void r8u_call_00257930(u32 p0);
extern void r8u_call_00257a08(u32 p0);

void r8u_fn_001a8ee8(R8uV001a8ee8_0 * value, s32 value2)
{
    s32 tmp = 0;
    R8uV001a8ee8_1 * ptr = 0;
    R8uV001a8ee8_1 * ptr2 = 0;
    float tmp2 = 0;
    float tmp3 = 0;
    float tmp4 = 0;
    float tmp5 = 0;
    float tmp6 = 0;
    float tmp7 = 0;
    float tmp8 = 0;
    float tmp9 = 0;
    float ptr3[3];

    tmp = r8u_call_00164c84(value2);
    if (tmp != 0) {
        tmp = r8u_call_001a4c70(value);
        if (tmp == 0) {
            tmp7 = (float)r8u_call_001a4b38(value);
            tmp8 = (float)r8u_call_001a4b50(value);
            tmp2 = (float)r8u_call_001a4b68(value);
            tmp2 = tmp7 + tmp2;
            tmp3 = (float)r8u_call_001a4b80(value);
            tmp3 = tmp8 + tmp3;
        }  else {
            ptr = (void *)r8u_call_001a4c94(value);
            ptr2 = (void *)r8u_call_001a4b98(value);
            tmp2 = ptr2->f_0;
            tmp3 = ptr->f_0;
            tmp7 = tmp2;
            if (tmp2 <= tmp3) {
                tmp7 = tmp3;
            }
            tmp6 = ptr2->f_4;
            tmp5 = ptr->f_4;
            tmp8 = tmp6;
            if (tmp6 <= tmp5) {
                tmp8 = tmp5;
            }
            tmp4 = tmp3 + ptr->f_8;
            if (tmp2 + ptr2->f_8 <= tmp3 + ptr->f_8) {
                tmp4 = tmp2 + ptr2->f_8;
            }
            tmp5 = tmp5 + ptr->f_c;
            if (tmp6 + ptr2->f_c <= tmp5) {
                tmp5 = tmp6 + ptr2->f_c;
            }
            if ((tmp4 - tmp7 <= 0.0f) || (tmp2 = tmp7 + (tmp4 - tmp7), tmp5 - tmp8 <= 0.0f)) {
                tmp8 = 0.0f;
                tmp7 = 0.0f;
                tmp2 = 0.0f;
                tmp3 = 0.0f;
            }  else {
                tmp3 = tmp8 + (tmp5 - tmp8);
            }
        }
        r8u_call_001a695c(value,&tmp9,ptr3);
        if ((((tmp7 <= tmp9) && (tmp9 < tmp2)) && (tmp8 <= ptr3[0])) && (ptr3[0] < tmp3)) {
            if (value2 == 0) {
                tmp = value->f_4c;
            }  else {
                r8u_call_00257a08(value2);
                tmp = value->f_4c;
            }
            if (tmp == 0) {
                value->f_4c = value2;
            }  else {
                r8u_call_00257930(value->f_4c);
                value->f_4c = value2;
            }
        }
    }
    return;
}