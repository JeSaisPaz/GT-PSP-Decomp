/* GT PSP EBOOT 0x0019bed4 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern u32 r8u_call_0016ad94(void * p0, u32 p1, void * p2);
extern float r8u_call_00199064(void * p0);
extern float r8u_call_001990a8(void * p0);
extern float r8u_call_00199100(void * p0);
extern void r8u_call_00199108(float p0, void * p1);
extern float r8u_call_00199144(void * p0);
extern u32 r8u_call_00199174(float p0, void * p1);
extern u32 r8u_call_00199214(float p0, void * p1);
extern u32 r8u_call_001993d8(void * p0, u32 p1);
extern u32 r8u_call_0019948c(void * p0, u32 p1);
extern void r8u_call_0019bab0(void *, u32);
extern void r8u_call_0019bd68(void *, u32);
extern void r8u_call_00230da8(u32 p0, void * p1);
extern void r8u_call_00232c3c(void * p0);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257b7c(void * p0);
extern u8 r8u_data_004a0a0c[];
extern u8 r8u_data_004a0a1c[];

u32 r8u_fn_0019bed4(R8uV0019bed4_0 * value, u32 value2, R8uV0019bed4_1 * value3)
{
    s8 tmp = 0;
    s32 tmp2 = 0;
    u32 tmp3 = 0;
    u32 tmp4 = 0;
    s32 tmp5 = 0;
    float tmp6 = 0;
    float tmp7 = 0;
    float tmp8 = 0;
    s32 ptr[4];

    if (value->f_154 == 0) {
        tmp5 = value3->f_28;
    }  else {
        tmp5 = value3->f_28;
        if (tmp5 == 0xff0d) {
            if (((value->f_13c) & 8) == 0) {
                r8u_call_0019bab0(value, value2);
                return 1;
            }
            value->f_13c =( value->f_13c) & 0xffffffef;
            r8u_call_0019bd68(value, value2);
            return 1;
        }
        if ((tmp5 == 0xff1b) && (((value->f_13c) & 8) != 0)) {
            value->f_13c = value->f_13c | 0x10;
            r8u_call_0019bd68(value, value2);
            return 1;
        }
    }
    tmp2 = r8u_call_001993d8(value,tmp5);
    if (tmp2 == 0) {
        tmp2 = r8u_call_0019948c(value,tmp5);
        if (tmp2 == 0) goto label_0019bfc4;
        tmp = value3->f_3c;
    }  else {
        tmp = value3->f_3c;
    }
    if (tmp == '\0') {
        r8u_call_00199108(value->f_120,value);
    }
    label_0019bfc4: tmp3 = r8u_call_0016ad94(value,value2,value3);
    if ((tmp3 == 0) && ((tmp4 = value->f_13c, (tmp4 & 8) != 0 || (value->f_154 == 0)))) {
        tmp6 = (float)r8u_call_00199064(value);
        tmp7 = (float)r8u_call_00199100(value);
        tmp6 = tmp6 - tmp7;
        if (tmp6 < 0.0f) {
            tmp6 = -tmp6;
        }
        tmp7 = (float)r8u_call_00199144(value);
        tmp8 = (float)r8u_call_001990a8(value);
        tmp6 = tmp6 / (tmp7 - tmp8);
        if (tmp7 - tmp8 == 0.0f) {
            tmp5 = 0;
        }  else {
            tmp2 = r8u_call_001993d8(value,tmp5);
            if (tmp2 == 0) {
                tmp5 = r8u_call_0019948c(value,tmp5);
                if (tmp5 == 0) {
                    tmp5 = 0;
                }  else {
                    tmp5 = r8u_call_00199174(value->f_134 + tmp6 * value->f_138, value);
                    tmp4 = value->f_13c;
                }
            }  else {
                tmp5 = r8u_call_00199214(value->f_134 + tmp6 * value->f_138, value);
                tmp4 = value->f_13c;
            }
        }
        tmp3 = (tmp4 & 0xf) >> 3;
        if (tmp5 != 0) {
            r8u_call_00232c3c(ptr);
            if (ptr[0] == 0) {
                r8u_call_00257b7c(r8u_data_004a0a0c);
            }
            r8u_call_00230da8(ptr[0],r8u_data_004a0a1c);
            r8u_call_002579ec(ptr);
            tmp3 = 1;
        }
    }
    return tmp3;
}