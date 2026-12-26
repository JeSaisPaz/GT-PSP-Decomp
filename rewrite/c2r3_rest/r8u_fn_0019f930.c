/* GT PSP EBOOT 0x0019f930 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_call_0016ad94(void *, u32, u32);
extern u32 r8u_call_0019f130(void * p0);
extern void * r8u_call_0019f868(float p0, float p1, void * p2, u32 p3);
extern void * r8u_call_001a6910(u32 p0);
extern void r8u_call_00207e48(void * p0, u32 p1, void * p2);
extern void r8u_call_0020dbf0(void * p0, u32 p1, void * p2);
extern void r8u_call_00230da8(u32 p0, u32 p1);
extern void r8u_call_00232c3c(void * p0);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257b7c(void * p0);
extern u32 r8u_scalar_00000000;
extern u8 r8u_data_004a0d34[];
extern u8 r8u_data_004a0d44[];
extern u8 r8u_data_004a0d80[];

s32 r8u_fn_0019f930(R8uV0019f930_1 * value, u32 value2, R8uV0019f930_2 * value3)
{
    R8uV0019f930_1 * tmp = 0;
    s32 tmp0 = 0;
    u32 tmp2 = 0;
    u32 tmp3 = 0;
    s32 tmp4 = 0;
    s32 * ptr = 0;
    s32 tmp5 = 0;
    s32 tmp6 = 0;
    s32 tmp7 = 0;
    s32 tmp8 = 0;
    s32 tmp9 = 0;
    s32 tmp10 = 0;
    s32 tmp11 = 0;
    s32 tmp12 = 0;
    s32 tmp13 = 0;
    s32 tmp14 = 0;
    s32 tmp15 = 0;
    R8uV0019f930_0 * ptr2 = 0;
    s32 tmp16 = 0;

    tmp0 = (s32)r8u_call_0016ad94(gt_ptr_from_u32(gt_u32_from_ptr(value)), value2, gt_u32_from_ptr(value3));
    if (tmp0 != 0) {
        return tmp0;
    }
    tmp2 = value3->f_28;
    if (tmp2 == 0xff1b) {
        tmp16 = r8u_call_0019f130(value);
        if (tmp16 != 0) {
            value = r8u_word_ptr(tmp16);
        }
        r8u_call_00207e48(&ptr2,value2,value);
        if (ptr2 == 0) {
            r8u_call_00257b7c(r8u_data_004a0d44);
        }
        tmp = GT_LOAD_P(R8uV0019f930_1, ptr2->f_0);
        label_0019fae0: tmp4 = 0;
        tmp16 = r8u_vcfn_0019f930_1(GT_LOAD_P(void, tmp->f_108), ptr2);
        if (tmp16 != 0) {
            tmp4 = 2;
        }
        r8u_call_002579ec(&ptr2);
        return tmp4;
    }
    if (tmp2 < 0xff1c) {
        if (tmp2 == 0xfee6) {
            if (((value->f_138) & 0x20) == 0) {
                return 0;
            }
            tmp = r8u_call_0019f868(-0.7071067690849304f,0.7071067690849304f,value,0);
            if (tmp == 0) {
                return 1;
            }
            ptr = &tmp8;
            r8u_call_00232c3c(ptr);
            tmp9 = tmp8;
            if (tmp8 != 0) {
                tmp3 = value->f_128;
                goto label_0019fe8c;
            }
        }  else if (tmp2 < 0xfee7) {
            if (tmp2 == 0xfee4) {
                if (((value->f_138) & 0x20) == 0) {
                    return 0;
                }
                tmp = r8u_call_0019f868(-0.7071067690849304f,-0.7071067690849304f,value,0);
                if (tmp == 0) {
                    return 1;
                }
                ptr = &tmp10;
                r8u_call_00232c3c(ptr);
                tmp9 = tmp10;
                if (tmp10 != 0) {
                    tmp3 = value->f_128;
                    goto label_0019fe8c;
                }
            }  else {
                if (tmp2 < 0xfee5) {
                    if (tmp2 != 0xfe20) {
                        return 0;
                    }
                    tmp = r8u_call_001a6910(value2);
                    if ((tmp != 0) && (((value->f_138) & 0x80) != 0)) {
                        return 0;
                    }
                    tmp = r8u_call_0019f868(0.0f,0.0f,value,2);
                    if (tmp == 0) {
                        return 1;
                    }
                    r8u_call_00232c3c(&tmp5);
                    if (tmp5 == 0) {
                        r8u_call_00257b7c(r8u_data_004a0d80);
                        tmp3 = value->f_128;
                    }  else {
                        tmp3 = value->f_128;
                    }
                    r8u_call_00230da8(tmp5,tmp3);
                    r8u_call_002579ec(&tmp5);
                    return 1;
                }
                if (((value->f_138) & 0x20) == 0) {
                    return 0;
                }
                tmp = r8u_call_0019f868(0.7071067690849304f,-0.7071067690849304f,value,0);
                if (tmp == 0) {
                    return 1;
                }
                ptr = &tmp9;
                r8u_call_00232c3c(ptr);
                if (tmp9 != 0) {
                    tmp3 = value->f_128;
                    goto label_0019fe8c;
                }
            }
        }  else if (tmp2 == 0xfefa) {
            if (((value->f_138) & 0x20) == 0) {
                return 0;
            }
            tmp = r8u_call_0019f868(gt_fpu_from_bits(value3->f_34),gt_fpu_from_bits(value3->f_38),value,0 );
            if (tmp == 0) {
                return 1;
            }
            ptr = &tmp11;
            r8u_call_00232c3c(ptr);
            tmp9 = tmp11;
            if (tmp11 != 0) {
                tmp3 = value->f_128;
                goto label_0019fe8c;
            }
        }  else if (tmp2 < 0xfefb) {
            if (tmp2 != 0xfee7) {
                return 0;
            }
            if (((value->f_138) & 0x20) == 0) {
                return 0;
            }
            tmp = r8u_call_0019f868(0.7071067690849304f,0.7071067690849304f,value,0);
            if (tmp == 0) {
                return 1;
            }
            ptr = &tmp7;
            r8u_call_00232c3c(ptr);
            tmp9 = tmp7;
            if (tmp7 != 0) {
                tmp3 = value->f_128;
                goto label_0019fe8c;
            }
        }  else {
            if (tmp2 != 0xff09) {
                if (tmp2 != 0xff0d) {
                    return 0;
                }
                tmp16 = r8u_call_0019f130(value);
                if (tmp16 != 0) {
                    value = r8u_word_ptr(tmp16);
                }
                r8u_call_0020dbf0(&ptr2,value2,value);
                if (ptr2 == 0) {
                    r8u_call_00257b7c(r8u_data_004a0d34);
                }
                tmp = GT_LOAD_P(R8uV0019f930_1, ptr2->f_0);
                goto label_0019fae0;
            }
            tmp = r8u_call_001a6910(value2);
            if ((tmp != 0) && (((value->f_138) & 0x80) != 0)) {
                return 0;
            }
            tmp3 = 2;
            if (((value3->f_2c) & 0x20) == 0) {
                tmp3 = 1;
            }
            tmp = r8u_call_0019f868(0.0f,0.0f,value,tmp3);
            if (tmp == 0) {
                return 1;
            }
            ptr = &tmp6;
            r8u_call_00232c3c(ptr);
            tmp9 = tmp6;
            if (tmp6 != 0) {
                tmp3 = value->f_128;
                goto label_0019fe8c;
            }
        }
    }  else if (tmp2 == 0xff54) {
        label_0019fb64: tmp = r8u_call_001a6910(value2);
        if ((tmp != 0) && (((value->f_138) & 0x80) != 0)) {
            return 0;
        }
        tmp = r8u_call_0019f868(0.0f,1.0f,value,0);
        if (tmp == 0) {
            return 1;
        }
        ptr = &tmp14;
        r8u_call_00232c3c(ptr);
        tmp9 = tmp14;
        if (tmp14 != 0) {
            tmp3 = value->f_128;
            goto label_0019fe8c;
        }
    }  else {
        if (tmp2 < 0xff55) {
            if (tmp2 != 0xff52) {
                if (tmp2 < 0xff53) {
                    if (tmp2 != 0xff51) {
                        return 0;
                    }
                    label_0019fbc0: tmp = r8u_call_001a6910(value2);
                    if ((tmp != 0) && (((value->f_138) & 0x80) != 0)) {
                        return 0;
                    }
                    tmp = r8u_call_0019f868(-1.0f,0.0f,value,0);
                    if (tmp == 0) {
                        return 1;
                    }
                    ptr = &tmp13;
                    r8u_call_00232c3c(ptr);
                    tmp9 = tmp13;
                    if (tmp13 != 0) {
                        tmp3 = value->f_128;
                        goto label_0019fe8c;
                    }
                }  else {
                    label_0019fc1c: tmp = r8u_call_001a6910(value2);
                    if ((tmp != 0) && (((value->f_138) & 0x80) != 0)) {
                        return 0;
                    }
                    tmp = r8u_call_0019f868(1.0f,0.0f,value,0);
                    if (tmp == 0) {
                        return 1;
                    }
                    ptr = &tmp12;
                    r8u_call_00232c3c(ptr);
                    tmp9 = tmp12;
                    if (tmp12 != 0) {
                        tmp3 = value->f_128;
                        goto label_0019fe8c;
                    }
                }
                goto label_0019fe80;
            }
        }  else if (tmp2 != 0xff97) {
            if (tmp2 < 0xff98) {
                if (tmp2 != 0xff96) {
                    return 0;
                }
                goto label_0019fbc0;
            }
            if (tmp2 == 0xff98) goto label_0019fc1c;
            if (tmp2 != 0xff99) {
                return 0;
            }
            goto label_0019fb64;
        }
        tmp = r8u_call_001a6910(value2);
        if ((tmp != 0) && (((value->f_138) & 0x80) != 0)) {
            return 0;
        }
        tmp = r8u_call_0019f868(0.0f,-1.0f,value,0);
        if (tmp == 0) {
            return 1;
        }
        ptr = &tmp15;
        r8u_call_00232c3c(ptr);
        tmp9 = tmp15;
        if (tmp15 != 0) {
            tmp3 = value->f_128;
            goto label_0019fe8c;
        }
    }
    label_0019fe80: r8u_call_00257b7c(r8u_data_004a0d80);
    tmp3 = value->f_128;
    label_0019fe8c: r8u_call_00230da8(tmp9,tmp3);
    r8u_call_002579ec(ptr);
    return 1;
}