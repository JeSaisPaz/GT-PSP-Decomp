/* GT PSP EBOOT 0x0019bab0 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_0016635c(void * p0, u32 p1, u32 p2, void * p3, void * p4);
extern void r8u_call_001669c4(u32 p0, void * p1, void * p2, void * p3, void * p4);
extern u32 r8u_call_00199044(void * p0);
extern u32 r8u_call_001993cc(void * p0);
extern u32 r8u_call_001a6910(u32 p0);
extern void r8u_call_001a7114(u32 p0, u32 p1);
extern void r8u_call_001ab5e8(u32 p0, u32 p1);
extern void r8u_call_00230da8(u32 p0, void * p1);
extern void r8u_call_00232c3c(void * p0);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ab8(void * p0, void * p1);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_00257b7c(void * p0);
extern void r8u_call_00272aa0(void * p0);
extern u32 r8u_scalar_00000000;
extern u8 r8u_data_004a085c[];
extern u8 r8u_data_004a0a0c[];
extern u8 r8u_data_004a0a14[];

void r8u_fn_0019bab0(R8uV0019bab0_1 * value, u32 value2)
{
    R8uV0019bab0_0 * tmp = 0;
    u32 tmp2 = 0;
    R8uV0019bab0_2 * ptr = 0;
    u32 tmp3 = 0;
    u32 tmp4 = 0;
    u32 tmp5 = 0;
    s32 ptr2[2];
    u8 ptr3[4];
    u32 ptr4[3];
    s32 tmp6 = 0;

    tmp6 = r8u_call_00199044(value);
    if (tmp6 != 0) {
        tmp6 = r8u_call_001993cc(value);
        if (tmp6 == 0) {
            ptr = ptr2 + 1;
            ptr2[1] = 0;
            r8u_call_001669c4(value->f_158,0,ptr,0,0);
            tmp3 = value->f_158;
            r8u_call_0016635c(value,0,0,0,ptr);
            r8u_call_001669c4(tmp3,0,0,0,ptr);
        }  else {
            ptr = ptr2 + 1;
            ptr2[1] = 0;
            r8u_call_001669c4(value->f_158,ptr,0,0,0);
            tmp3 = value->f_158;
            r8u_call_0016635c(value,0,0,ptr,0);
            r8u_call_001669c4(tmp3,0,0,ptr,0);
        }
    }
    r8u_call_00232c3c(ptr2);
    if (ptr2[0] == 0) {
        r8u_call_00257b7c(r8u_data_004a0a0c);
    }
    r8u_call_00230da8(ptr2[0],r8u_data_004a0a14);
    r8u_call_002579ec(ptr2);
    value->f_13c =(( value->f_13c) & 0xffffffef)| 8;
    if (GT_LOAD_P(R8uV0019bab0_2, value->f_160) != 0) {
        r8u_call_00272aa0(ptr3);
        r8u_call_00272aa0(ptr4);
        tmp4 = value2;
        r8u_call_00257ab8(&tmp5,&tmp4);
        if ((void *)ptr4 != (void *)&tmp5) {
            r8u_call_00257ad8(ptr4,tmp5);
        }
        r8u_call_002579ec(&tmp5);
        ptr = GT_LOAD_P(R8uV0019bab0_2, value->f_160);
        if (ptr == 0) {
            r8u_call_00257b7c(r8u_data_004a085c);
            tmp6 = r8u_scalar_00000000;
        }  else {
            tmp = GT_LOAD_P(R8uV0019bab0_0, ptr->f_0);
        }
        r8u_vcfn_0019bab0_1(GT_LOAD_P(void, tmp->f_cc), ptr, ptr3, 1, ptr4);
        r8u_call_002579ec(ptr4);
        r8u_call_002579ec(ptr3);
    }
    tmp2 = r8u_call_001a6910(value2);
    value->f_13c =(( value->f_13c) & 0xfffffffb)| (tmp2 & 1) << 2;
    r8u_call_001ab5e8(value2,0);
    r8u_call_001a7114(value2,value->f_154);
    value->f_150 = value->f_120;
    return;
}