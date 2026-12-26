/* GT PSP EBOOT 0x0019bd68 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_0019906c(float p0, void * p1);
extern void r8u_call_001990d0(float p0, void * p1);
extern void r8u_call_00199108(float p0, void * p1);
extern void r8u_call_001a7114(u32 p0, u32 p1);
extern void r8u_call_001ab5e8(u32 p0, u32 p1);
extern void r8u_call_00230da8(u32 p0, void * p1);
extern void r8u_call_00232c3c(void * p0);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ab8(void * p0, void * p1);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_00257b7c(void * p0);
extern void r8u_call_00272aa0(void * p0);
extern u8 r8u_data_004a085c[];
extern u8 r8u_data_004a0a0c[];
extern u8 r8u_data_004a0a14[];
extern GT_PTR32(void) r8u_scalar_00000000;

void r8u_fn_0019bd68(R8uV0019bd68_1 * value, u32 value2)
{
    R8uV0019bd68_0 * tmp = 0;
    u32 tmp2 = 0;
    R8uV0019bd68_2 * ptr = 0;
    u32 tmp3 = 0;
    u32 tmp4 = 0;
    s32 tmp5 = 0;
    u8 ptr2[4];
    u32 ptr3[4];

    r8u_call_00232c3c(&tmp5);
    if (tmp5 == 0) {
        r8u_call_00257b7c(r8u_data_004a0a0c);
    }
    r8u_call_00230da8(tmp5,r8u_data_004a0a14);
    r8u_call_002579ec(&tmp5);
    tmp2 = value->f_13c;
    if ((tmp2 & 0x10) != 0) {
        r8u_call_0019906c(gt_fpu_from_bits(value->f_150),value);
        r8u_call_001990d0(gt_fpu_from_bits(value->f_120),value);
        r8u_call_00199108(gt_fpu_from_bits(value->f_120),value);
        tmp2 = value->f_13c;
    }
    value->f_13c = tmp2 & 0xfffffff7;
    r8u_call_001ab5e8(value2,(tmp2 & 7) >> 2);
    r8u_call_001a7114(value2,0);
    if (GT_LOAD_P(R8uV0019bd68_2, value->f_164) != 0) {
        r8u_call_00272aa0(ptr2);
        r8u_call_00272aa0(ptr3);
        tmp3 = value2;
        r8u_call_00257ab8(&tmp4,&tmp3);
        if ((void *)ptr3 != (void *)&tmp4) {
            r8u_call_00257ad8(ptr3,tmp4);
        }
        r8u_call_002579ec(&tmp4);
        ptr = GT_LOAD_P(R8uV0019bd68_2, value->f_164);
        if (ptr == 0) {
            r8u_call_00257b7c(r8u_data_004a085c);
            tmp = GT_LOAD_P(void, r8u_scalar_00000000);
        }  else {
            tmp = GT_LOAD_P(R8uV0019bd68_0, ptr->f_0);
        }
        r8u_vcfn_0019bd68_1(GT_LOAD_P(void, tmp->f_cc), ptr, ptr2, 1, ptr3);
        r8u_call_002579ec(ptr3);
        r8u_call_002579ec(ptr2);
    }
    return;
}