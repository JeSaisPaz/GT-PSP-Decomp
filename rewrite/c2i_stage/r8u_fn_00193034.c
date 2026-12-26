/* GT PSP EBOOT 0x00193034 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern float r8u_call_00191cb0(u32 p0);
extern void r8u_call_001921cc(void * p0);
extern void r8u_call_001921e4(u32 p0, u32 p1, u32 p2);
extern void r8u_call_00192200(void * p0, u32 p1);
extern void r8u_call_00192cbc(u32 p0);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257b7c(void * p0);
extern void r8u_call_00331254(u32 p0, u32 p1, u32 p2);
extern void r8u_call_003ecbf0(void * p0, void * p1, void * p2);
extern void * r8u_call_003eccd0(void * p0, u32 p1);
extern void r8u_call_003ecf4c(u32 p0, u32 p1, void * p2);
extern void r8u_call_003ed298(void * p0, u32 p1, u32 p2, void * p3);
extern void r8u_call_003ed5d4(void * p0, void * p1, void * p2);
extern void r8u_call_003ed768(void * p0, u32 p1, u32 p2, void * p3);
extern u32 r8u_scalar_00000000;
extern u8 r8u_data_004a02e0[];

void r8u_fn_00193034(R8uV00193034_2 * value, R8uV00193034_6 * other, s8 value3)
{
    R8uV00193034_6 * ptr = 0;
    R8uV00193034_0 * tmp = 0;
    u32 tmp2 = 0;
    R8uV00193034_4 * ptr2 = 0;
    s32 tmp3 = 0;
    R8uV00193034_1 * tmp4 = 0;
    void * tmp5 = 0;
    u32 tmp6 = 0;
    s32 tmp7 = 0;
    s32 tmp8 = 0;
    u32 tmp9 = 0;
    s32 tmp10 = 0;
    u32 tmp11 = 0;
    void * tmp12 = 0;
    u32 tmp13 = 0;
    u32 tmp14 = 0;
    float tmp15 = 0;
    u8 tmp16 = 0;
    u8 ptr3[3];
    R8uV00193034_6 * ptr4 = 0;
    R8uV00193034_6 * ptr5 = 0;
    R8uV00193034_6 * ptr6 = 0;
    R8uV00193034_6 * ptr7 = 0;
    R8uV00193034_6 * ptr8 = 0;
    u8 ptr9[8];
    u32 tmp17 = 0;
    u32 tmp18 = 0;
    s32 tmp19 = 0;
    u32 tmp20 = 0;
    s32 tmp21 = 0;
    R8uV00193034_4 * ptr10 = 0;
    R8uV00193034_4 * ptr11 = 0;
    R8uV00193034_4 * ptr12 = 0;
    u8 ptr13[48];
    R8uV00193034_3 * ptr14 = 0;
    R8uV00193034_2 * tmp22 = 0;
    s32 tmp23 = 0;
    u32 tmp24 = 0;
    s32 tmp25 = 0;
    s32 tmp26 = 0;

    (void)tmp12;

    ptr = (void *)GT_LOAD_P(R8uV00193034_7, other->f_0);
    tmp22 = value;
    if ((ptr == 0) || (tmp23 = r8u_vcfn_00193034_1(GT_LOAD_P(void, GT_LOAD_P(R8uV00193034_7, ptr->f_0)->f_7c), ptr), tmp23 == 0)) {
        tmp23 = (s32)((tmp22->f_12c ^ 4) << 0x1d) >> 0x1f;
        tmp4 = (void *)(((u8 *)tmp22)+ tmp23 * -0xc + 0x150);
        tmp19 = tmp4->f_8;
        tmp4->f_8 = 0;
        tmp20 = tmp4->f_c;
        tmp4->f_c = 0;
        tmp21 = tmp4->f_10;
        tmp4->f_10 = 0;
        r8u_call_003ecf4c(tmp19,tmp20,&tmp16);
        if (tmp19 != 0) {
            r8u_call_00331254(tmp19,((tmp21 - tmp19) >> 2) << 2,4);
        }
        *(u32 *)(void *)((u8 *)(tmp22) + ((tmp23 * -4) + (0x170))) = 0;
    }  else {
        ptr = (void *)GT_LOAD_P(R8uV00193034_7, other->f_0);
        if (ptr == 0) {
            r8u_call_00257b7c(r8u_data_004a02e0);
            tmp23 = r8u_scalar_00000000;
        }  else {
            tmp = (R8uV00193034_0 *)GT_LOAD_P(R8uV00193034_7, ptr->f_0);
        }
        tmp2 = r8u_vcfn_00193034_2(GT_LOAD_P(void, tmp->f_7c), ptr);
        tmp11 = tmp2 - 1;
        ptr10 = 0;
        ptr11 = 0;
        ptr12 = 0;
        tmp9 = tmp11;
        if (tmp11 != (tmp11 / 3) * 3) {
            for (tmp9 = tmp2;
            tmp9 != (tmp9 / 3) * 3;
            tmp9 = tmp9 + 1) {
            }
        }
        tmp24 = tmp9 + 1;
        r8u_call_003ed768(&ptr10,0,tmp24,ptr9);
        if (value3 == '\0') {
            if (tmp2 != 0) {
                ptr = (void *)GT_LOAD_P(R8uV00193034_7, other->f_0);
                tmp6 = 0;
                while( 1 ) {
                    if (ptr == 0) {
                        r8u_call_00257b7c(r8u_data_004a02e0);
                        tmp23 = r8u_scalar_00000000;
                    }  else {
                        tmp = (R8uV00193034_0 *)GT_LOAD_P(R8uV00193034_7, ptr->f_0);
                    }
                    r8u_vcfn_00193034_3(GT_LOAD_P(void, tmp->f_84), &ptr8, ptr, tmp6);
                    ptr = ptr8;
                    ptr2 = (void *)(((u32 *)ptr10)+ tmp6 * 2);
                    if (ptr8 == 0) {
                        r8u_call_00257b7c(r8u_data_004a02e0);
                    }
                    r8u_vcfn_00193034_4(GT_LOAD_P(void, GT_LOAD_P(R8uV00193034_7, ptr->f_0)->f_84), &ptr7, ptr, 0);
                    ptr = ptr7;
                    if (ptr7 == 0) {
                        r8u_call_00257b7c(r8u_data_004a02e0);
                        tmp23 = r8u_scalar_00000000;
                    }  else {
                        tmp = (R8uV00193034_0 *)GT_LOAD_P(R8uV00193034_7, ptr7->f_0);
                    }
                    tmp14 = gt_fpu_bits(r8u_vcfn_00193034_5(GT_LOAD_P(void, tmp->f_54), ptr));
                    ptr2->f_0 = tmp14;
                    r8u_call_002579ec(&ptr7);
                    ptr2 = ptr10;
                    ptr = ptr8;
                    if (ptr8 == 0) {
                        r8u_call_00257b7c(r8u_data_004a02e0);
                    }
                    r8u_vcfn_00193034_6(GT_LOAD_P(void, GT_LOAD_P(R8uV00193034_7, ptr->f_0)->f_84), &ptr6, ptr, 1);
                    ptr = ptr6;
                    if (ptr6 == 0) {
                        r8u_call_00257b7c(r8u_data_004a02e0);
                        tmp23 = r8u_scalar_00000000;
                    }  else {
                        tmp = (R8uV00193034_0 *)GT_LOAD_P(R8uV00193034_7, ptr6->f_0);
                    }
                    tmp14 = gt_fpu_bits(r8u_vcfn_00193034_7(GT_LOAD_P(void, tmp->f_54), ptr));
                    ((u32 *)ptr2)[tmp6 * 2 + 1] = tmp14;
                    r8u_call_002579ec(&ptr6);
                    r8u_call_002579ec(&ptr8);
                    if (tmp2 == tmp6 + 1) break;
                    ptr = (void *)GT_LOAD_P(R8uV00193034_7, other->f_0);
                    tmp6 = tmp6 + 1;
                }
            }
            tmp14 = ((((u32 *)ptr10)+ tmp11 * 2))[1];
            tmp13 = ((u32 *)ptr10)[tmp11 * 2];
            if (tmp2 < tmp24) {
                tmp23 = tmp2 << 3;
                tmp4 = 0;
                do {
                    ptr2 = (void *)(((u8 *)ptr10) + tmp23);
                    tmp25 = tmp25 + 1;
                    ptr2->f_4 = tmp14;
                    tmp23 = tmp23 + 8;
                    ptr2->f_0 = tmp13;
                }  while (tmp25 != tmp24 - tmp2);
            }
        }  else {
            if (tmp2 != 0) {
                ptr = (void *)GT_LOAD_P(R8uV00193034_7, other->f_0);
                tmp6 = 0;
                while( 1 ) {
                    if (ptr == 0) {
                        r8u_call_00257b7c(r8u_data_004a02e0);
                        tmp23 = r8u_scalar_00000000;
                    }  else {
                        tmp = (R8uV00193034_0 *)GT_LOAD_P(R8uV00193034_7, ptr->f_0);
                    }
                    r8u_vcfn_00193034_8(GT_LOAD_P(void, tmp->f_84), &ptr8, ptr, tmp11);
                    ptr = ptr8;
                    ptr2 = (void *)(((u32 *)ptr10)+ tmp6 * 2);
                    if (ptr8 == 0) {
                        r8u_call_00257b7c(r8u_data_004a02e0);
                    }
                    r8u_vcfn_00193034_9(GT_LOAD_P(void, GT_LOAD_P(R8uV00193034_7, ptr->f_0)->f_84), &ptr5, ptr, 0);
                    ptr = ptr5;
                    if (ptr5 == 0) {
                        r8u_call_00257b7c(r8u_data_004a02e0);
                        tmp23 = r8u_scalar_00000000;
                    }  else {
                        tmp = (R8uV00193034_0 *)GT_LOAD_P(R8uV00193034_7, ptr5->f_0);
                    }
                    tmp14 = gt_fpu_bits(r8u_vcfn_00193034_10(GT_LOAD_P(void, tmp->f_54), ptr));
                    ptr2->f_0 = tmp14;
                    r8u_call_002579ec(&ptr5);
                    ptr2 = ptr10;
                    ptr = ptr8;
                    if (ptr8 == 0) {
                        r8u_call_00257b7c(r8u_data_004a02e0);
                    }
                    r8u_vcfn_00193034_11(GT_LOAD_P(void, GT_LOAD_P(R8uV00193034_7, ptr->f_0)->f_84), &ptr4, ptr, 1);
                    ptr = ptr4;
                    if (ptr4 == 0) {
                        r8u_call_00257b7c(r8u_data_004a02e0);
                        tmp23 = r8u_scalar_00000000;
                    }  else {
                        tmp = (R8uV00193034_0 *)GT_LOAD_P(R8uV00193034_7, ptr4->f_0);
                    }
                    tmp11 = tmp11 - 1;
                    tmp14 = gt_fpu_bits(r8u_vcfn_00193034_12(GT_LOAD_P(void, tmp->f_54), ptr));
                    ((u32 *)ptr2)[tmp6 * 2 + 1] = tmp14;
                    r8u_call_002579ec(&ptr4);
                    r8u_call_002579ec(&ptr8);
                    if (tmp2 == tmp6 + 1) break;
                    ptr = (void *)GT_LOAD_P(R8uV00193034_7, other->f_0);
                    tmp6 = tmp6 + 1;
                }
            }
            tmp17 = ptr10->f_0;
            tmp18 = ptr10->f_4;
            if (tmp2 < tmp24) {
                tmp23 = 0;
                do {
                    if (ptr11 == ptr12) {
                        r8u_call_003ed5d4(&ptr10,ptr11,&tmp17);
                    }  else {
                        if (ptr11 != 0) {
                            ptr11->f_0 = tmp17;
                            ptr11->f_4 = tmp18;
                        }
                        ptr11 = (void *)(((u32 *)ptr11)+ 2);
                    }
                    tmp23 = tmp23 + 1;
                }  while (tmp23 != tmp24 - tmp2);
            }
        }
        tmp23 = (s32)((tmp22->f_12c ^ 4) << 0x1d) >> 0x1f;
        tmp4 = (void *)(((u8 *)tmp22)+ tmp23 * -0xc + 0x150);
        ptr14 = (void *)((void *)(((u8 *)tmp4)+ 8));
        tmp9 = tmp9 / 3;
        r8u_call_001921cc(ptr13);
        tmp3 = tmp4->f_8;
        tmp4 = r8u_word_ptr((ptr14->f_4 - tmp3) >> 2);
        if (tmp9 < (u32)(tmp25 * 0x38e38e39)) {
            r8u_call_003eccd0(ptr14,tmp3 + tmp9 * 0x24);
        }  else {
            r8u_call_003ed298(ptr14,ptr14->f_4,tmp9 + tmp25 * -0x38e38e39,ptr13);
        }
        tmp23 = r8u_ptr_word(tmp23 * -4 + tmp22);
        tmp->f_170 = 0;
        if (tmp9 != 0) {
            tmp2 = 0;
            tmp3 = 0;
            tmp4 = 0;
            do {
                tmp10 = tmp3 + ptr14->f_0;
                tmp5 = tmp4;
                tmp7 = 0;
                do {
                    tmp8 = tmp7 + 1;
                    r8u_call_001921e4(tmp10,tmp7,((u8 *)ptr10) + tmp5);
                    tmp26 = tmp26 + 8;
                    tmp7 = tmp8;
                }  while (tmp8 != 4);
                r8u_call_00192cbc(tmp10);
                tmp15 = (float)r8u_call_00191cb0(tmp10);
                tmp2 = tmp2 + 1;
                tmp3 = tmp3 + 0x24;
                tmp25 = tmp25 + 0x18;
                tmp->f_170 = tmp->f_170 + tmp15;
            }  while (tmp9 != tmp2);
        }
        r8u_call_003ecbf0(ptr10,ptr11,ptr3);
        if (ptr10 != 0) {
            r8u_call_00331254(0, 0, 0);
        }
    }
    r8u_call_00192200(tmp22,0);
    return;
}