/* GT PSP EBOOT 0x001a6708 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001a4920(void *, float);
extern float r8u_call_001a54ec(float p0, float p1, float p2, float p3);
extern u32 r8u_call_00325034(float p0, float p1, void *);
extern void r8u_call_003304e0(void * p0);
extern void r8u_call_0033057c(void * p0);
extern u8 r8u_data_004f0a2c[];

void r8u_fn_001a6708(float value, R8uV001a6708_0 * value2)
{
    float tmp = 0;
    float tmp2 = 0;
    float tmp3 = 0;
    float tmp4 = 0;
    float tmp5 = 0;

    r8u_call_001a4920(value2, value);
    if ((((value2->f_c0 == 0) || (((u8) value2->f_fc) == '\0')) || (((u8) value2->f_fd) == '\0')) || ((((u8) value2->f_6d) != '\0' || (value2->f_fa == '\0')))) {
        return;
    }
    r8u_call_003304e0(r8u_data_004f0a2c);
    tmp2 = value2->f_e4;
    tmp3 = r8u_abs(tmp2 - gt_fpu_from_bits(value2->f_7c));
    tmp4 = value * 60.0f * 0.22500001f;
    tmp5 = r8u_abs(gt_fpu_from_bits(value2->f_e8) - gt_fpu_from_bits(value2->f_88));
    if (tmp3 < 1.0f) {
        value2->f_7c = gt_fpu_bits(tmp2);
        value2->f_74 = 0;
        value2->f_78 = 0;
    }  else {
        tmp = r8u_call_001a54ec(tmp2,gt_fpu_from_bits(value2->f_7c),8.0f,tmp4);
        value2->f_7c = gt_fpu_bits(tmp);
        value2->f_74 = 0;
        value2->f_78 = 0;
    }
    if (tmp5 < 1.0f) {
        value2->f_80 = 0;
        value2->f_88 = value2->f_e8;
        value2->f_84 = 0;
    }  else {
        tmp = r8u_call_001a54ec(gt_fpu_from_bits(value2->f_e8),gt_fpu_from_bits(value2->f_88),8.0f, tmp4);
        value2->f_88 = gt_fpu_bits(tmp);
        value2->f_80 = 0;
        value2->f_84 = 0;
    }
    if ((tmp3 < 1.0f) && (tmp5 < 1.0f)) {
        tmp2 = value2->f_ec;
        if (r8u_abs(tmp2 - value2->f_94) < 1.0f) {
            value2->f_94 = tmp2;
            value2->f_90 = 0;
            value2->f_8c = 0;
            value2->f_fa = 0;
        }  else {
            r8u_call_00325034(tmp2,tmp4, ((u8 *) value2) + 0x8c);
        }
        value2->f_fb = 1;
    }
    r8u_call_0033057c(r8u_data_004f0a2c);
    return;
}