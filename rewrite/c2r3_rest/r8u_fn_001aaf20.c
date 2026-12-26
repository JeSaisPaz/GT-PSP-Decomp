/* GT PSP EBOOT 0x001aaf20 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001c4c70(u32 p0, void * p1, void * p2);
extern void r8u_call_001c5c34(void * p0);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257b7c(void * p0);
extern u32 r8u_call_0035c804(void * p0, u32 p1);
extern void r8u_call_0038142c(void * p0, void * p1);
extern u32 r8u_scalar_00000000;
extern u8 r8u_data_004a10bc[];
extern u8 r8u_data_004a118c[];
extern u8 r8u_data_00570fd0[];

void r8u_fn_001aaf20(u32 value, u32 value2, s32 value3, R8uV001aaf20_1 * fourth)
{
    R8uV001aaf20_0 * tmp = 0;
    R8uV001aaf20_2 * ptr = 0;
    u8 tmp2 = 0;
    u8 ptr2[3];
    void * tmp3 = 0;
    void * tmp4 = 0;
    s32 tmp5 = 0;
    s32 tmp6 = 0;

    (void)value;
    (void)value2;

    if (value3 == 2) {
        r8u_call_001c5c34(&tmp5);
        if (tmp5 == 0) {
            r8u_call_00257b7c(r8u_data_004a118c);
            ptr = (void *)GT_LOAD_P(void, fourth->f_0);
        }  else {
            ptr = (void *)GT_LOAD_P(void, fourth->f_0);
        }
        if (ptr == 0) {
            r8u_call_00257b7c(r8u_data_004a10bc);
            tmp6 = r8u_scalar_00000000;
        }  else {
            tmp = GT_LOAD_P(R8uV001aaf20_0, ptr->f_0);
        }
        r8u_vcfn_001aaf20_1(GT_LOAD_P(void, tmp->f_c), &tmp4, ptr);
        ptr = (void *)GT_LOAD_P(void, fourth->f_4);
        if (ptr == 0) {
            r8u_call_00257b7c(r8u_data_004a10bc);
            tmp6 = r8u_scalar_00000000;
        }  else {
            tmp = GT_LOAD_P(R8uV001aaf20_0, ptr->f_0);
        }
        r8u_vcfn_001aaf20_2(GT_LOAD_P(void, tmp->f_c), &tmp3, ptr);
        r8u_call_001c4c70(tmp5,&tmp4,&tmp3);
        if (((void *)((void *)(r8u_off((void *)(tmp3), -12))) != (void *)r8u_data_00570fd0) && (tmp6 = r8u_call_0035c804((void *)(r8u_off((void *)(tmp3), -4)),0xffffffff), tmp6 < 1)) {
            r8u_call_0038142c((void *)((void *)(r8u_off((void *)(tmp3), -12))),ptr2);
        }
        if (((void *)((void *)(r8u_off((void *)(tmp4), -12))) != (void *)r8u_data_00570fd0) && (tmp6 = r8u_call_0035c804((void *)(r8u_off((void *)(tmp4), -4)),0xffffffff), tmp6 < 1)) {
            r8u_call_0038142c((void *)((void *)(r8u_off((void *)(tmp4), -12))),&tmp2);
        }
        r8u_call_002579ec(&tmp5);
    }
    return;
}