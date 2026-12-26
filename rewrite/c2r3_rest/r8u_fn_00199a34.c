/* GT PSP EBOOT 0x00199a34 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_00165160(void * p0);
extern void r8u_call_001990d0(float p0, void * p1);
extern void r8u_call_00199108(float p0, void * p1);
extern void r8u_call_001fe218(void * p0, void *);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00265b3c(void * p0, void * p1);
extern void r8u_call_00265d68(void * p0);
extern u32 r8u_call_00277fd0(void * p0, void * p1, void * p2);
extern u8 r8u_data_004a0950[];
extern u8 r8u_data_004a0958[];
extern u8 r8u_data_004a0960[];
extern u8 r8u_data_004a0964[];

void r8u_fn_00199a34(R8uV00199a34_0 * value, void *object2)
{
    void * tmp = 0;
    void * tmp2 = 0;
    u8 ptr[4];
    u8 ptr2[4];
    u8 ptr3[4];
    u8 ptr4[4];
    GT_PTR32(void) ptr5[4];

    r8u_call_001fe218(value, object2);
    GT_STORE_P(value->f_158 , value);
    r8u_call_00165160(ptr5);
    r8u_call_00265b3c(ptr4,r8u_data_004a0950);
    r8u_call_00277fd0(value,ptr5,ptr4);
    r8u_call_00265d68(ptr4);
    if (GT_LOAD_P(void, ptr5[0]) != 0) {
        GT_STORE_P(value->f_154 , GT_LOAD_P(void, ptr5[0]));
        *(u32 *)(void *)((u8 *)GT_LOAD_P(void, ptr5[0]) + 0xe0) = *(u32 *)(void *)((u8 *)GT_LOAD_P(void, ptr5[0]) + 0xe0) & 0xffffbfff;
        tmp2 = GT_LOAD_P(void, value->f_154);
        GT_STORE_P(value->f_158 , tmp2);
        r8u_call_00265b3c(ptr3,r8u_data_004a0958);
        r8u_call_00277fd0(tmp2,ptr5,ptr3);
        r8u_call_00265d68(ptr3);
        tmp = GT_LOAD_P(void, ptr5[0]);
        if (GT_LOAD_P(void, ptr5[0]) != 0) {
            GT_STORE_P(value->f_158 , GT_LOAD_P(void, ptr5[0]));
            r8u_call_00265b3c(ptr2,r8u_data_004a0960);
            r8u_call_00277fd0(tmp,ptr5,ptr2);
            r8u_call_00265d68(ptr2);
            if (GT_LOAD_P(void, ptr5[0]) != 0) {
                GT_STORE_P(value->f_158 , GT_LOAD_P(void, ptr5[0]));
            }
        }
    }
    tmp2 = GT_LOAD_P(void, value->f_158);
    r8u_call_00265b3c(ptr,r8u_data_004a0964);
    r8u_call_00277fd0(tmp2,ptr5,ptr);
    r8u_call_00265d68(ptr);
    if (GT_LOAD_P(void, ptr5[0]) != 0) {
        GT_STORE_P(value->f_15c , GT_LOAD_P(void, ptr5[0]));
    }
    value->f_13c =( value->f_13c) & 0xfffffff7;
    r8u_call_001990d0(gt_fpu_from_bits(value->f_120),value);
    r8u_call_00199108(gt_fpu_from_bits(value->f_120),value);
    r8u_call_002579ec(ptr5);
    return;
}