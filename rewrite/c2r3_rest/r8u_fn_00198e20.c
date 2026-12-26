/* GT PSP EBOOT 0x00198e20 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001982b0(void * p0, void * p1);
extern void r8u_call_001982cc(void * p0, void * p1);
extern void r8u_call_001984b4(void * p0, void *);
extern void r8u_call_001a7370(void * p0, void * p1);
extern void r8u_call_001b73a8(void * p0, void * p1);
extern void r8u_call_00257930(void *);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257a08(void * p0);
extern void r8u_call_00257b7c(void * p0);
extern void r8u_call_00294674(void * p0, void * p1);
extern u32 r8u_call_0035c804(void * p0, u32 p1);
extern void r8u_call_0038142c(void * p0, void * p1);
extern u8 r8u_data_004a07d4[];
extern u8 r8u_data_004a082c[];
extern u8 r8u_data_00570fd0[];
extern GT_PTR32(void) r8u_scalar_00000000;

void r8u_fn_00198e20(u32 value, u32 value2, s32 value3, R8uV00198e20_2 * value4)
{
    R8uV00198e20_0 * tmp = 0;
    R8uV00198e20_1 * tmp2 = 0;
    void * tmp3 = 0;
    R8uV00198e20_3 * ptr = 0;
    u8 ptr2[4];
    u8 ptr3[4];
    void * tmp4 = 0;
    R8uV00198e20_1 * tmp5 = 0;
    u32 tmp6 = 0;
    s32 ptr4[3];
    s32 tmp7 = 0;

    (void)value;
    (void)value2;

    if (2 < value3) {
        r8u_call_001984b4(&tmp5, gt_ptr_from_u32(value2));
        r8u_call_001a7370(&tmp6,value4);
        tmp2 = tmp5;
        if (tmp5 == 0) {
            r8u_call_00257b7c(r8u_data_004a082c);
        }
        tmp2->f_1c = tmp6;
        r8u_call_001b73a8(ptr4,(void *)(((u8 *)value4)+ 4));
        tmp2 = tmp5;
        tmp = r8u_word_ptr(ptr4[0]);
        if (tmp5 == 0) {
            r8u_call_00257b7c(r8u_data_004a082c);
            tmp = r8u_word_ptr(ptr4[0]);
        }
        tmp3 = 0;
        if (tmp != 0) {
            r8u_call_00257a08(tmp);
            tmp3 = tmp;
        }
        if (GT_LOAD_P(void, tmp2->f_20) == 0) {
            GT_STORE_P(tmp2->f_20 , tmp3);
        }  else {
            r8u_call_00257930(GT_LOAD_P(void, tmp2->f_20));
            GT_STORE_P(tmp2->f_20 , tmp3);
        }
        tmp2 = tmp5;
        if (tmp5 == 0) {
            r8u_call_00257b7c(r8u_data_004a082c);
            ptr = GT_LOAD_P(R8uV00198e20_3, value4->f_8);
        }  else {
            ptr = GT_LOAD_P(R8uV00198e20_3, value4->f_8);
        }
        if (ptr == 0) {
            r8u_call_00257b7c(r8u_data_004a07d4);
            tmp = GT_LOAD_P(void, r8u_scalar_00000000);
        }  else {
            tmp = GT_LOAD_P(R8uV00198e20_0, ptr->f_0);
        }
        r8u_vcfn_00198e20_1(GT_LOAD_P(void, tmp->f_c), &tmp4, ptr);
        r8u_call_001982cc(tmp2,&tmp4);
        if (((void *)((void *)(r8u_off((void *)(tmp4), -12))) != (void *)r8u_data_00570fd0) && (tmp7 = r8u_call_0035c804((void *)(r8u_off((void *)(tmp4), -4)),0xffffffff), tmp7 < 1)) {
            r8u_call_0038142c((void *)((void *)(r8u_off((void *)(tmp4), -12))),ptr2);
        }
        if (3 < value3) {
            if (tmp5 == 0) {
                r8u_call_00257b7c(r8u_data_004a082c);
            }
            r8u_call_00294674(ptr3,(void *)(((u8 *)value4)+ 0xc));
            r8u_call_001982b0(tmp5,ptr3);
            r8u_call_002579ec(ptr3);
        }
        r8u_call_002579ec(ptr4);
        r8u_call_002579ec(&tmp6);
        r8u_call_002579ec(&tmp5);
    }
    return;
}