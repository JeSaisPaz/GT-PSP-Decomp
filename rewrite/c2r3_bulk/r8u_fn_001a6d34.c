/* GT PSP EBOOT 0x001a6d34 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern u32 r8u_call_00161ce0(void * p0);
extern void r8u_call_00165b98(void * p0, void * p1, void * p2, void * p3, void * p4);
extern void r8u_call_001a4a78(void * p0, void * p1, void * p2);
extern u32 r8u_call_001a6c8c(void * p0);
extern u32 r8u_call_001b94dc(void * p0);
extern void r8u_call_003304e0(void * p0);
extern void r8u_call_0033057c(void * p0);
extern u8 r8u_data_004f0a2c[];
extern u8 r8u_data_004f0acc[];

void r8u_fn_001a6d34(R8uV001a6d34_0 * value, R8uV001a6d34_1 * value2)
{
    s8 tmp = 0;
    int tmp2 = 0;
    s32 tmp3 = 0;
    s32 tmp4 = 0;
    float tmp5 = 0;
    float tmp6 = 0;
    float pt[2];   /* sp+0: the point 0x1a4a78 adjusts in place */
    float rect[4]; /* sp+8: the rect 0x165b98 fills */

    if (value2 == 0) {
        return;
    }
    tmp3 = r8u_call_001b94dc(value2);
    tmp4 = r8u_call_001a6c8c(value);
    if (tmp3 != tmp4) {
        return;
    }
    if (((value2->f_e0) & 0x1000000) != 0) {
        tmp3 = r8u_call_00161ce0(value2);
        if (tmp3 != 0) {
            rect[0] = 0.0f;
            rect[1] = 0.0f;
            rect[2] = 0.0f;
            rect[3] = 0.0f;
            r8u_call_00165b98(value2,&rect[0],&rect[1],&rect[2],&rect[3]);
            rect[2] = rect[2] + rect[0];
            rect[3] = rect[3] + rect[1];
            r8u_call_003304e0(r8u_data_004f0acc);
            if ((((0.1f < r8u_abs(value->f_c8 - rect[0])) || (0.1f < r8u_abs(value->f_cc - rect[1]))) || (0.1f < r8u_abs(value->f_d0 - rect[2]))) || (tmp2 = 0, 0.1f < r8u_abs(value->f_d4 - rect[3]))) {
                tmp2 = 1;
                if ((void *)((void *)(((u8 *)value)+ 200)) != &rect[0]) {
                    value->f_c8 = rect[0];
                    value->f_d4 = rect[3];
                    value->f_cc = rect[1];
                    value->f_d0 = rect[2];
                }
                tmp5 = value->f_d8;
            }  else {
                tmp5 = value->f_d8;
            }
            if (tmp5 == value2->f_d4) {
                tmp5 = value->f_dc;
            }  else {
                value->f_d8 = value2->f_d4;
                tmp2 = 1;
                tmp5 = value->f_dc;
            }
            if (tmp5 == value2->f_d8) {
                tmp5 = value2->f_dc;
            }  else {
                value->f_dc = value2->f_d8;
                tmp2 = 1;
                tmp5 = value2->f_dc;
            }
            if (value->f_e0 != tmp5) {
                value->f_e0 = tmp5;
                tmp2 = 1;
            }
            r8u_call_0033057c(r8u_data_004f0acc);
            tmp = ((u8) value->f_f8);
            goto label_001a6f14;
        }
    }
    tmp2 = 0;
    tmp = ((u8) value->f_f8);
    label_001a6f14: if (((tmp != '\0') || (((u8) value->f_f9) != '\0')) && (tmp2)) {
        r8u_call_003304e0(r8u_data_004f0a2c);
        pt[0] = value->f_c8 + 1.0f;
        pt[1] = value->f_cc + 1.0f;
        pt[0] = pt[0] + ((value->f_d0 - 1.0f) - pt[0]) * value->f_d8;
        pt[1] = pt[1] + ((value->f_d4 - 1.0f) - pt[1]) * value->f_dc;
        r8u_call_001a4a78(value,&pt[0],&pt[1]);
        if (((u8) value->f_f8) == '\0') {
            tmp = ((u8) value->f_f9);
        }  else {
            value->f_e4 = pt[0];
            tmp = ((u8) value->f_f9);
        }
        if (tmp == '\0') {
            tmp6 = value->f_e0;
        }  else {
            value->f_e8 = pt[1];
            tmp6 = value->f_e0;
        }
        value->f_fa = 1;
        value->f_ec = tmp6;
        r8u_call_0033057c(r8u_data_004f0a2c);
    }
    return;
}