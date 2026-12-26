/* GT PSP EBOOT 0x001a5654 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void * r8u_call_001601c4(void * p0, u32 p1);
extern void r8u_call_001a500c(float p0, float p1, void * p2, void * p3);
extern void r8u_call_001a5064(float p0, float p1, void * p2, u32 p3);
extern u32 r8u_call_0036041c(void * p0);
extern void r8u_call_00360494(void * p0);
extern float r8u_call_003622c4(float p0);
extern float r8u_call_00362524(float p0);
extern u32 r8u_scalar_00488c10;
extern u32 r8u_scalar_00488c14;
extern u32 r8u_scalar_004f0b0c;
extern u32 r8u_scalar_004f0b10;
extern u32 r8u_scalar_004f0b54;
extern u32 r8u_scalar_004f0b58;
extern u8 r8u_data_004f0af8[];
extern u8 r8u_data_004f0b00[];
extern u8 r8u_data_004f0b0c[];
extern u8 r8u_data_004f0b14[];
extern u8 r8u_data_004f0b54[];
extern u8 r8u_scalar_004f0af8;
extern u8 r8u_scalar_004f0b00;
extern void *r8u_scalar_004f0b08;

void r8u_fn_001a5654(float value, float value2, float value3, R8uV001a5654_0 * fourth, R8uV001a5654_3 * arg_ptr_4, s32 value6)
{
    int tmp = 0;
    int tmp2 = 0;
    s32 tmp3 = 0;
    void * tmp4 = 0;
    R8uV001a5654_4 * ptr = 0;
    R8uV001a5654_4 * ptr2 = 0;
    R8uV001a5654_5 * ptr3 = 0;
    R8uV001a5654_6 * ptr4 = 0;
    s32 tmp5 = 0;
    R8uV001a5654_3 * ptr5 = 0;
    u32 tmp6 = 0;
    u32 tmp7 = 0;
    float tmp8 = 0;
    float tmp9 = 0;
    float tmp10 = 0;
    float tmp11 = 0;
    float tmp12 = 0;
    float tmp13 = 0;
    float tmp14 = 0;
    float tmp15 = 0;
    float ptr6[10];
    float tmp16 = 0;
    float tmp17 = 0;
    float ptr7[28];
    float ptr8[5];
    float tmp18 = 0;
    float tmp19 = 0;
    float tmp20 = 0;
    u32 tmp21 = 0;
    float tmp22 = 0;
    u32 tmp23 = 0;
    u32 tmp24 = 0;
    s32 ptr9[57];
    R8uV001a5654_0 * ptr10 = 0;
    R8uV001a5654_5 * ptr11 = 0;
    u32 tmp25 = 0;
    float tmp26 = 0;

    (void)tmp16;
    (void)tmp17;
    (void)tmp18;
    (void)tmp19;
    (void)tmp20;
    (void)tmp21;
    (void)tmp22;
    (void)tmp23;
    (void)tmp24;

    ptr2 = (R8uV001a5654_4 *)ptr6;
    ptr10 = fourth;
    if ((0.0f < value) && (0.0f < value2)) {
        tmp12 = value2 * 0.5f;
        tmp11 = value * 0.5f;
        if (value3 <= 0.0f) {
            if (value6 == 0) {
                ptr6[4] = 0.0f;
                ptr6[0] = 0.0f;
                ptr6[1] = 0.0f;
                ptr6[3] = 0.0f;
                ptr6[2] = value;
                ptr6[5] = value2;
                ptr6[6] = value;
                ptr6[7] = value2;
                if (arg_ptr_4 == 0) {
                    r8u_vcfn_001a5654_1(GT_LOAD_P(void, GT_LOAD_P(R8uV001a5654_1, fourth->f_0)->f_10c), fourth, r8u_scalar_00488c14, 4, ptr6, 0, 0);
                }  else {
                    tmp20 = arg_ptr_4->f_14;
                    ptr8[0] = arg_ptr_4->f_0;
                    ptr8[1] = arg_ptr_4->f_4;
                    ptr8[2] = arg_ptr_4->f_8;
                    ptr8[3] = arg_ptr_4->f_c;
                    ptr8[4] = arg_ptr_4->f_18;
                    tmp18 = arg_ptr_4->f_1c;
                    tmp19 = arg_ptr_4->f_10;
                    r8u_vcfn_001a5654_2(GT_LOAD_P(void, GT_LOAD_P(R8uV001a5654_1, fourth->f_0)->f_10c), fourth, r8u_scalar_00488c14, 4, ptr6, ptr8, 0);
                }
            }  else {
                tmp24 = 0;
                ptr8[2] = 0.0f;
                ptr8[3] = 0.0f;
                tmp18 = 0.0f;
                tmp21 = 0;
                tmp23 = 0;
                tmp3 = 4;
                do {
                    tmp = tmp3 != -1;
                    tmp3 = tmp3 + -1;
                }  while (tmp);
                ptr7[3] = 1.0f;
                ptr2 = (R8uV001a5654_4 *)ptr7;
                while( 1 ) {
                    ptr2->f_8 = 1.0f;
                    ptr2->f_4 = 1.0f;
                    ptr2->f_0 = 1.0f;
                    if ((void *)(((float *)ptr2)+ 4 )== (void *)ptr7 + 0x18) break;
                    ptr2->f_1c = 1.0f;
                    ptr2 = (void *)(((float *)ptr2)+ 4);
                }
                ptr8[0] = tmp11;
                ptr8[1] = tmp12;
                ptr8[4] = value;
                tmp19 = value;
                tmp20 = value2;
                tmp22 = value2;
                if (arg_ptr_4 != 0) {
                    r8u_call_001a500c(tmp11 / value,tmp12 / value2,ptr6,arg_ptr_4);
                    tmp3 = 1;
                    ptr2 = (R8uV001a5654_4 *)ptr6;
                    ptr5 = arg_ptr_4;
                    do {
                        ptr2 = (void *)(((float *)ptr2)+ 2);
                        tmp11 = ptr5->f_4;
                        tmp3 = tmp3 + 1;
                        ptr2->f_0 = ptr5->f_0;
                        ptr5 = (void *)(((float *)ptr5)+ 2);
                        ptr2->f_4 = tmp11;
                    }  while (tmp3 != 5);
                    tmp16 = arg_ptr_4->f_0;
                    tmp17 = arg_ptr_4->f_4;
                }
                tmp5 = 1;
                ptr2 = (R8uV001a5654_4 *)ptr7;
                r8u_call_001a5064(ptr8[0] / value,ptr8[1] / value2,ptr7,value6);
                tmp3 = value6;
                do {
                    ptr2 = (void *)(((float *)ptr2)+ 4);
                    tmp5 = tmp5 + 1;
                    r8u_call_001601c4(ptr2,tmp3);
                    tmp3 = tmp3 + 0x10;
                }  while (tmp5 != 5);
                r8u_call_001601c4(ptr7 + 0x14,value6);
                ptr2 = (void *)0;
                if (arg_ptr_4 != 0) {
                    ptr2 = (R8uV001a5654_4 *)ptr6;
                }
                r8u_vcfn_001a5654_3(GT_LOAD_P(void, GT_LOAD_P(R8uV001a5654_1, ptr10->f_0)->f_10c), ptr10, r8u_scalar_00488c10, 6, ptr8, ptr2, ptr7);
            }
        }  else {
            tmp13 = tmp11;
            if (tmp12 <= tmp11) {
                tmp13 = tmp12;
            }
            if (tmp13 <= value3) {
                value3 = tmp13;
            }
            tmp13 = value - value3;
            tmp15 = value2 - value3;
            if ((r8u_scalar_004f0b00 == '\0') && (tmp3 = r8u_call_0036041c(r8u_data_004f0b00), tmp3 != 0)) {
                tmp3 = 9;
                do {
                    tmp = tmp3 != 0;
                    tmp3 = tmp3 + -1;
                }  while (tmp);
                r8u_call_00360494(r8u_data_004f0b00);
            }
            if ((r8u_scalar_004f0af8 == '\0') && (tmp3 = r8u_call_0036041c(r8u_data_004f0af8), tmp3 != 0)) {
                ptr4 = r8u_data_004f0b14;
                r8u_scalar_004f0b10 = 0;
                tmp14 = 0.1963495f;
                r8u_scalar_004f0b0c = 0;
                tmp9 = 0.0f;
                do {
                    tmp6 = r8u_call_00362524(tmp9);
                    tmp10 = tmp9 + tmp14;
                    tmp7 = r8u_call_003622c4(tmp9);
                    ptr4->f_0 = tmp7;
                    ptr4->f_4 = tmp6;
                    ptr4 = (void *)(((u32 *)ptr4)+ 2);
                    tmp9 = tmp10;
                }  while (ptr4 != (void *)r8u_data_004f0b54);
                r8u_scalar_004f0b58 = 0x3f800000;
                r8u_scalar_004f0b54 = 0;
                r8u_scalar_004f0b08 = r8u_ptr_word(r8u_data_004f0b0c);
                r8u_call_00360494(r8u_data_004f0af8);
            }
            tmp3 = 0xd;
            do {
                tmp = tmp3 != 0;
                tmp3 = tmp3 + -1;
            }  while (tmp);
            tmp3 = 0xd;
            do {
                tmp = tmp3 != 0;
                tmp3 = tmp3 + -1;
            }  while (tmp);
            ptr11 = (R8uV001a5654_5 *)ptr9;
            ptr9[3] = 0x3f800000;
            ptr3 = (R8uV001a5654_5 *)ptr9;
            while( 1 ) {
                ptr3->f_8 = 0x3f800000;
                ptr3->f_4 = 0x3f800000;
                ptr3->f_0 = 0x3f800000;
                if ((void *)(((s32 *)ptr3)+ 4 )== (void *)ptr9 + 0x38) break;
                ptr3->f_1c = 0x3f800000;
                ptr3 = (void *)(((s32 *)ptr3)+ 4);
            }
            ptr6[0] = value3;
            tmp25 = r8u_scalar_00488c10;
            ptr5 = (void *)0x4da87c;
            ptr6[1] = value3;
            ptr6[2] = tmp13;
            ptr6[3] = value3;
            ptr6[4] = tmp13;
            ptr6[5] = tmp15;
            ptr6[6] = value3;
            ptr6[7] = tmp15;
            do {
                tmp14 = ptr2->f_0;
                tmp9 = ptr2->f_4;
                ptr3 = ptr11;
                tmp3 = 0;
                do {
                    tmp10 = ptr5->f_4;
                    tmp5 = tmp3 + 1;
                    tmp8 = value3 * (float)r8u_scalar_004f0b08[tmp3 * 2] * ptr5->f_0 + tmp14;
                    ptr7[tmp3 * 2] = tmp8;
                    tmp10 = value3 * (float)(r8u_scalar_004f0b08 + tmp3 * 2)[1] * tmp10 + tmp9;
                    ptr7[tmp3 * 2 + 1] = tmp10;
                    if (arg_ptr_4 != 0) {
                        r8u_call_001a500c(tmp8 / value,tmp10 / value2,ptr8 + tmp3 * 2,arg_ptr_4);
                    }
                    if (value6 != 0) {
                        r8u_call_001a5064(ptr7[tmp3 * 2] / value,ptr7[tmp3 * 2 + 1] / value2, ptr3,value6);
                    }
                    ptr3 = (void *)(((s32 *)ptr3)+ 4);
                    tmp3 = tmp5;
                }  while (tmp5 != 10);
                ptr = (R8uV001a5654_4 *)ptr8;
                if (arg_ptr_4 == 0) {
                    ptr = 0;
                }
                ptr3 = ptr11;
                if (value6 == 0) {
                    ptr3 = 0;
                }
                r8u_vcfn_001a5654_4(GT_LOAD_P(void, GT_LOAD_P(R8uV001a5654_1, ptr10->f_0)->f_10c), ptr10, tmp25, 10, ptr7, ptr, ptr3);
                ptr2 = (void *)(((float *)ptr2)+ 2);
                ptr5 = (void *)(((float *)ptr5)+ 2);
            }  while (ptr6 + 8 != tmp26);
            if (value3 < tmp11) {
                if (value3 < tmp12) {
                    ptr9[0x38] = 0xe;
                    ptr7[0] = tmp11;
                    ptr7[1] = tmp12;
                    ptr7[0x12] = tmp13;
                    ptr7[0x19] = tmp15;
                    ptr7[0x1b] = value3;
                    ptr7[2] = 0.0f;
                    ptr7[3] = value3;
                    ptr7[4] = value3;
                    ptr7[5] = value3;
                    ptr7[6] = value3;
                    ptr7[7] = 0.0f;
                    ptr7[8] = tmp13;
                    ptr7[9] = 0.0f;
                    ptr7[10] = tmp13;
                    ptr7[0xb] = value3;
                    ptr7[0xc] = value;
                    ptr7[0xd] = value3;
                    ptr7[0xe] = value;
                    ptr7[0xf] = tmp15;
                    ptr7[0x10] = tmp13;
                    ptr7[0x11] = tmp15;
                    ptr7[0x13] = value2;
                    ptr7[0x14] = value3;
                    ptr7[0x15] = value2;
                    ptr7[0x16] = value3;
                    ptr7[0x17] = tmp15;
                    ptr7[0x18] = 0.0f;
                    ptr7[0x1a] = 0.0f;
                }  else {
                    ptr9[0x38] = 6;
                    ptr7[0] = tmp11;
                    ptr7[1] = tmp12;
                    ptr7[6] = tmp13;
                    ptr7[10] = value3;
                    ptr7[2] = value3;
                    ptr7[3] = 0.0f;
                    ptr7[4] = tmp13;
                    ptr7[5] = 0.0f;
                    ptr7[7] = value2;
                    ptr7[8] = value3;
                    ptr7[9] = value2;
                    ptr7[0xb] = 0.0f;
                }
            }  else {
                ptr9[0x38] = 0;
                if (value3 < tmp12) {
                    ptr7[0] = tmp11;
                    ptr9[0x38] = 6;
                    ptr7[1] = tmp12;
                    ptr7[9] = tmp15;
                    ptr7[0xb] = value3;
                    ptr7[2] = 0.0f;
                    ptr7[3] = value3;
                    ptr7[4] = value;
                    ptr7[5] = value3;
                    ptr7[6] = value;
                    ptr7[7] = tmp15;
                    ptr7[8] = 0.0f;
                    ptr7[10] = 0.0f;
                }
            }
            tmp = arg_ptr_4 != 0;
            tmp2 = value6 != 0;
            if (((tmp) || (tmp2)) && (ptr9[0x38] != 0)) {
                tmp5 = 0;
                ptr2 = (R8uV001a5654_4 *)ptr7;
                tmp3 = 0;
                ptr3 = ptr11;
                do {
                    tmp4 = ((u8 *)ptr8) + tmp3;
                    tmp5 = tmp5 + 1;
                    tmp3 = tmp3 + 8;
                    if (tmp) {
                        r8u_call_001a500c(ptr2->f_0 / value,ptr2->f_4 / value2,tmp4,arg_ptr_4);
                    }
                    if (tmp2) {
                        r8u_call_001a5064(ptr2->f_0 / value,ptr2->f_4 / value2,ptr3,value6);
                    }
                    ptr2 = (void *)(((float *)ptr2)+ 2);
                    ptr3 = (void *)(((s32 *)ptr3)+ 4);
                }  while (ptr9[0x38] != tmp5);
            }
            ptr2 = (R8uV001a5654_4 *)ptr8;
            if (!tmp) {
                ptr2 = 0;
            }
            if (!tmp2) {
                ptr11 = 0;
            }
            r8u_vcfn_001a5654_5(GT_LOAD_P(void, GT_LOAD_P(R8uV001a5654_1, ptr10->f_0)->f_10c), ptr10, r8u_scalar_00488c10, ptr9[0x38], ptr7, ptr2, ptr11);
        }
    }
    return;
}