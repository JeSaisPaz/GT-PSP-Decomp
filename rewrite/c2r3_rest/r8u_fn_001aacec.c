/* GT PSP EBOOT 0x001aacec - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001c5024(u32 p0, void * p1, void * p2);
extern void r8u_call_001c5c34(void * p0);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257b7c(void * p0);
extern u32 r8u_call_0035c804(void * p0, u32 p1);
extern void r8u_call_0038142c(void * p0, void * p1);
extern void r8u_call_00381eb8(void * p0, void * p1, void * p2);
extern u32 r8u_scalar_00000000;
extern u8 r8u_data_0048874c[];
extern u8 r8u_data_004a10bc[];
extern u8 r8u_data_004a118c[];
extern u8 r8u_data_00570fd0[];

void r8u_fn_001aacec(u32 value, u32 value2, s32 value3, R8uV001aacec_1 * fourth)
{
    R8uV001aacec_0 * tmp = 0;
    R8uV001aacec_2 * ptr = 0;
    s32 * ptr2 = 0;
    u8 tmp2 = 0;
    u8 tmp3 = 0;
    u8 tmp4 = 0;
    u8 tmp5 = 0;
    u8 ptr3[4];
    void * tmp6 = 0;
    void * tmp7 = 0;
    s32 tmp8 = 0;
    void * tmp9 = 0;
    void * tmp10 = 0;
    s32 tmp11 = 0;
    s32 tmp12 = 0;

    (void)value;
    (void)value2;

    if (value3 == 1) {
        ptr2 = &tmp11;
        r8u_call_001c5c34(ptr2);
        if (tmp11 == 0) {
            r8u_call_00257b7c(r8u_data_004a118c);
        }
        r8u_call_00381eb8(&tmp10,r8u_data_0048874c,ptr3);
        ptr = (void *)GT_LOAD_P(void, fourth->f_0);
        if (ptr == 0) {
            r8u_call_00257b7c(r8u_data_004a10bc);
            tmp12 = r8u_scalar_00000000;
        }  else {
            tmp = GT_LOAD_P(R8uV001aacec_0, ptr->f_0);
        }
        r8u_vcfn_001aacec_1(GT_LOAD_P(void, tmp->f_c), &tmp9, ptr);
        r8u_call_001c5024(tmp11,&tmp10,&tmp9);
        if (((void *)((void *)(r8u_off((void *)(tmp9), -12))) != (void *)r8u_data_00570fd0) && (tmp12 = r8u_call_0035c804((void *)(r8u_off((void *)(tmp9), -4)),0xffffffff), tmp12 < 1)) {
            r8u_call_0038142c((void *)((void *)(r8u_off((void *)(tmp9), -12))),&tmp5);
        }
        if (((void *)((void *)(r8u_off((void *)(tmp10), -12))) != (void *)r8u_data_00570fd0) && (tmp12 = r8u_call_0035c804((void *)(r8u_off((void *)(tmp10), -4)),0xffffffff), tmp12 < 1)) {
            r8u_call_0038142c((void *)((void *)(r8u_off((void *)(tmp10), -12))),&tmp4);
        }
    }  else {
        if (value3 != 2) {
            return;
        }
        ptr2 = &tmp8;
        r8u_call_001c5c34(ptr2);
        if (tmp8 == 0) {
            r8u_call_00257b7c(r8u_data_004a118c);
            ptr = (void *)GT_LOAD_P(void, fourth->f_0);
        }  else {
            ptr = (void *)GT_LOAD_P(void, fourth->f_0);
        }
        if (ptr == 0) {
            r8u_call_00257b7c(r8u_data_004a10bc);
            tmp12 = r8u_scalar_00000000;
        }  else {
            tmp = GT_LOAD_P(R8uV001aacec_0, ptr->f_0);
        }
        r8u_vcfn_001aacec_2(GT_LOAD_P(void, tmp->f_c), &tmp7, ptr);
        ptr = (void *)GT_LOAD_P(void, fourth->f_4);
        if (ptr == 0) {
            r8u_call_00257b7c(r8u_data_004a10bc);
            tmp12 = r8u_scalar_00000000;
        }  else {
            tmp = GT_LOAD_P(R8uV001aacec_0, ptr->f_0);
        }
        r8u_vcfn_001aacec_3(GT_LOAD_P(void, tmp->f_c), &tmp6, ptr);
        r8u_call_001c5024(tmp8,&tmp7,&tmp6);
        if (((void *)((void *)(r8u_off((void *)(tmp6), -12))) != (void *)r8u_data_00570fd0) && (tmp12 = r8u_call_0035c804((void *)(r8u_off((void *)(tmp6), -4)),0xffffffff), tmp12 < 1)) {
            r8u_call_0038142c((void *)((void *)(r8u_off((void *)(tmp6), -12))),&tmp3);
        }
        if (((void *)((void *)(r8u_off((void *)(tmp7), -12))) != (void *)r8u_data_00570fd0) && (tmp12 = r8u_call_0035c804((void *)(r8u_off((void *)(tmp7), -4)),0xffffffff), tmp12 < 1)) {
            r8u_call_0038142c((void *)((void *)(r8u_off((void *)(tmp7), -12))),&tmp2);
        }
    }
    r8u_call_002579ec(ptr2);
    return;
}