/* GT PSP EBOOT 0x001a6a94 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"
#include "../include/gt_fpu.h"

extern void r8u_call_001a4a78(void * p0, void * p1, void * p2);
extern void r8u_call_003304e0(void * p0);
extern u32 r8u_call_0033057c(void * p0);
extern u8 r8u_data_004f0a2c[];

u32 r8u_fn_001a6a94(float value, float value2, R8uV001a6a94_0 * value3)
{
    s8 tmp = 0;
    u8 tmp2 = 0;

    r8u_call_003304e0(r8u_data_004f0a2c);
    if (value3->f_f8 == '\0') {
        value3->f_e4 = gt_fpu_bits(gt_fpu_from_bits(value3->f_e4) + value);
        tmp = value3->f_f9;
    }  else {
        tmp = value3->f_f9;
    }
    if (tmp == '\0') {
        value3->f_e8 = gt_fpu_bits(gt_fpu_from_bits(value3->f_e8) + value2);
    }
    r8u_call_001a4a78(value3,(void *)(((u8 *)value3)+ 0xe4),(void *)(((u8 *)value3)+ 0xe8));
    if (value3->f_f8 == '\0') {
        value3->f_74 = 0;
        value3->f_7c = value3->f_e4;
        value3->f_78 = 0;
        tmp = value3->f_f9;
    }  else {
        tmp = value3->f_f9;
    }
    if (tmp == '\0') {
        value3->f_80 = 0;
        value3->f_88 = value3->f_e8;
        value3->f_84 = 0;
        tmp = value3->f_f8;
    }  else {
        tmp = value3->f_f8;
    }
    tmp2 = 1;
    if ((tmp == '\0') && (tmp2 = 0, value3->f_f9 != '\0')) {
        tmp2 = 1;
    }
    value3->f_fa = tmp2;
    return r8u_call_0033057c(r8u_data_004f0a2c);
}