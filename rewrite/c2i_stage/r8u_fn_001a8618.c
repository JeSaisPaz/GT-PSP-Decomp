/* GT PSP EBOOT 0x001a8618 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001a4c24(void * p0);
extern void r8u_call_001e0bc4(u32 p0, void * p1, u32 p2);
extern void r8u_call_00257b7c(void * p0);
extern void r8u_call_00346c54(void * p0, void * p1, u32 p2);
extern u32 r8u_scalar_00488c14;
extern u8 r8u_data_004a10a4[];

void r8u_fn_001a8618(float value, float value2, float value3, float value4, float value5, float value6, R8uV001a8618_2 * arg_ptr_6, void * value8, u32 value9, R8uV001a8618_1 * arg_ptr_9)
{
    int tmp = 0;
    s32 tmp2 = 0;
    s32 tmp3 = 0;
    R8uV001a8618_4 * ptr = 0;
    R8uV001a8618_4 * ptr2 = 0;
    float tmp4 = 0;
    float tmp5 = 0;
    float tmp6 = 0;
    float tmp7 = 0;
    float tmp8 = 0;
    float tmp9 = 0;
    float tmp10 = 0;
    float tmp11 = 0;
    float tmp12 = 0;
    float tmp13 = 0;
    float tmp14 = 0;
    u8 ptr3[32];
    float tmp15 = 0;
    float tmp16 = 0;
    float tmp17 = 0;
    float tmp18 = 0;
    float tmp19 = 0;
    float tmp20 = 0;
    float tmp21 = 0;
    float tmp22 = 0;
    float tmp23 = 0;
    float tmp24 = 0;
    float tmp25 = 0;
    float tmp26 = 0;
    float tmp27 = 0;
    float tmp28 = 0;
    float tmp29 = 0;
    float tmp30 = 0;
    float tmp31 = 0;
    float tmp32 = 0;
    float tmp33 = 0;
    float tmp34 = 0;
    float tmp35 = 0;
    float tmp36 = 0;
    float tmp37 = 0;
    float tmp38 = 0;
    s32 tmp39 = 0;
    u8 * ptr4 = 0;
    void * tmp40 = 0;
    R8uV001a8618_4 * ptr5 = 0;

    (void)tmp14;
    (void)tmp16;
    (void)tmp17;
    (void)tmp18;
    (void)tmp21;
    (void)tmp22;
    (void)tmp24;
    (void)tmp25;
    (void)tmp26;
    (void)tmp29;
    (void)tmp30;
    (void)tmp32;
    (void)tmp33;
    (void)tmp34;

    tmp40 = value8;
    r8u_vcfn_001a8618_1(GT_LOAD_P(void, GT_LOAD_P(R8uV001a8618_3, arg_ptr_6->f_0)->f_150), arg_ptr_6);
    tmp2 = 2;
    do {
        tmp = tmp2 != -1;
        tmp2 = tmp2 + -1;
    }  while (tmp);
    ptr4 = 0;
    if (arg_ptr_9->f_0 != 0) {
        r8u_call_001e0bc4(arg_ptr_9->f_0,ptr3,0);
        arg_ptr_6->f_118 = 1;
        arg_ptr_6->f_11c = arg_ptr_9->f_0;
        ptr4 = ptr3;
    }
    tmp2 = 3;
    do {
        tmp = tmp2 != 0;
        tmp2 = tmp2 + -1;
    }  while (tmp);
    tmp2 = 3;
    do {
        tmp = tmp2 != 0;
        tmp2 = tmp2 + -1;
    }  while (tmp);
    for (tmp2 = 3;
    tmp2 != 0;
    tmp2 = tmp2 + -1) {
    }
    tmp2 = (s32)value;
    if (value != 0.0f) {
        if (value == (float)tmp2) {
            if (value == 1.0f) {
                tmp2 = tmp2 + 1;
            }
        }  else {
            tmp2 = tmp2 + 1;
        }
        if (0 < tmp2) {
            tmp39 = 1;
            value2 = value2 * 0.5f;
            ptr5 = (void *)((void *)(((u8 *)tmp40)+ 8));
            do {
                ptr = ptr5;
                r8u_call_00346c54(&tmp9,tmp40,value9);
                tmp3 = 0;
                ptr2 = ptr;
                while( 1 ) {
                    tmp3 = tmp3 + 1;
                    if (tmp2 <= tmp3) {
                        tmp2 = arg_ptr_9->f_8;
                        goto label_001a8a74;
                    }
                    if (tmp3 == 0) break;
                    r8u_call_00346c54(&tmp11,ptr,value9);
                    if (tmp3 == tmp2 + -1) {
                        tmp14 = ((void *)ptr)[-1] + (value - (float)tmp3) * (ptr2->f_4 - ((void *)ptr)[-1]);
                        tmp13 = ((void *)ptr)[-2] + (value - (float)tmp3) * (ptr2->f_0 - ((void *)ptr)[-2]);
                        r8u_call_00346c54(&tmp11,&tmp13,value9);
                    }
                    tmp6 = tmp11 - tmp9;
                    tmp7 = tmp12 - tmp10;
                    tmp8 = r8u_sqrt(tmp6 * tmp6 + tmp7 * tmp7);
                    if (tmp8 != 0.0f) {
                        tmp35 = tmp7 * (value2 / tmp8);
                        tmp36 = tmp6 * (value2 / tmp8);
                        if (0.0f <= tmp35) {
                            tmp35 = tmp35 + 1.0f;
                        }  else {
                            tmp35 = tmp35 - 1.0f;
                        }
                        if (tmp39 != 0) {
                            tmp33 = tmp9 - tmp35;
                            tmp31 = tmp35 + tmp9;
                            tmp34 = tmp36 + tmp10;
                            tmp32 = tmp10 - tmp36;
                        }
                        tmp37 = tmp11 - tmp35;
                        tmp38 = tmp36 + tmp12;
                        tmp35 = tmp35 + tmp11;
                        tmp36 = tmp12 - tmp36;
                        r8u_vcfn_001a8618_2(GT_LOAD_P(void, GT_LOAD_P(R8uV001a8618_3, arg_ptr_6->f_0)->f_10c), arg_ptr_6, r8u_scalar_00488c14, 4, &tmp31, ptr4, 0);
                        if ((tmp39 != 0) && (arg_ptr_9->f_8 != 0)) {
                            if (value5 == 0.0f) {
                                value5 = value2;
                            }
                            tmp4 = value5 * -(tmp6 / tmp8);
                            tmp27 = value5 * -(tmp7 / tmp8);
                            tmp5 = tmp4 + tmp9;
                            tmp28 = tmp27 + tmp10;
                            tmp4 = tmp4 * value6;
                            tmp27 = tmp27 * value6;
                            tmp30 = tmp4 + tmp28;
                            tmp23 = tmp27 + tmp9;
                            tmp29 = tmp5 - tmp27;
                            tmp24 = tmp10 - tmp4;
                            tmp25 = tmp9 - tmp27;
                            tmp26 = tmp4 + tmp10;
                            tmp27 = tmp27 + tmp5;
                            tmp28 = tmp28 - tmp4;
                        }
                        if ((tmp3 == tmp2 + -1) && (arg_ptr_9->f_4 != 0)) {
                            if (value3 == 0.0f) {
                                value3 = value2;
                            }
                            tmp19 = value3 * (tmp7 / tmp8);
                            tmp6 = value3 * (tmp6 / tmp8);
                            tmp20 = tmp19 + tmp12;
                            tmp7 = tmp6 + tmp11;
                            tmp19 = tmp19 * value4;
                            tmp6 = tmp6 * value4;
                            tmp15 = tmp19 + tmp11;
                            tmp21 = tmp7 - tmp19;
                            tmp22 = tmp6 + tmp20;
                            tmp16 = tmp12 - tmp6;
                            tmp17 = tmp11 - tmp19;
                            tmp18 = tmp6 + tmp12;
                            tmp19 = tmp19 + tmp7;
                            tmp20 = tmp20 - tmp6;
                        }
                        tmp39 = 0;
                        tmp9 = tmp11;
                        tmp31 = tmp35;
                        tmp10 = tmp12;
                        tmp32 = tmp36;
                        tmp33 = tmp37;
                        tmp34 = tmp38;
                    }
                    ptr2 = (void *)(((float *)ptr2)+ 2);
                    ptr = (void *)(((float *)ptr)+ 2);
                }
            }  while( 1 );
        }
        tmp2 = arg_ptr_9->f_8;
        label_001a8a74: if (tmp2 != 0) {
            arg_ptr_6->f_118 = 1;
            tmp2 = arg_ptr_9->f_8;
            if (tmp2 == 0) {
                r8u_call_00257b7c(r8u_data_004a10a4);
            }
            r8u_call_001e0bc4(tmp2,ptr3,0);
            arg_ptr_6->f_11c = arg_ptr_9->f_8;
            r8u_vcfn_001a8618_3(GT_LOAD_P(void, GT_LOAD_P(R8uV001a8618_3, arg_ptr_6->f_0)->f_10c), arg_ptr_6, r8u_scalar_00488c14, 4, &tmp23, ptr3, 0);
        }
        if (arg_ptr_9->f_4 != 0) {
            arg_ptr_6->f_118 = 1;
            tmp2 = arg_ptr_9->f_4;
            if (tmp2 == 0) {
                r8u_call_00257b7c(r8u_data_004a10a4);
            }
            r8u_call_001e0bc4(tmp2,ptr3,0);
            arg_ptr_6->f_11c = arg_ptr_9->f_4;
            r8u_vcfn_001a8618_4(GT_LOAD_P(void, GT_LOAD_P(R8uV001a8618_3, arg_ptr_6->f_0)->f_10c), arg_ptr_6, r8u_scalar_00488c14, 4, &tmp15, ptr3, 0);
        }
        r8u_call_001a4c24(arg_ptr_6);
        r8u_vcfn_001a8618_5(GT_LOAD_P(void, GT_LOAD_P(R8uV001a8618_3, arg_ptr_6->f_0)->f_154), arg_ptr_6);
    }
    return;
}