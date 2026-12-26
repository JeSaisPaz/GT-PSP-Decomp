/* GT PSP EBOOT 0x00194838 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_call_001d4374(void);
extern void r8u_call_001fd338(void * p0, void * p1);
extern void r8u_call_001fe218(void * p0, void *);
extern void r8u_call_00257930(u32 p0);
extern u32 r8u_call_002579ec(void * p0);
extern void r8u_call_00257ab8(void * p0, void * p1);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_00257b7c(void * p0);
extern void r8u_call_00265b3c(void * p0, void * p1);
extern void r8u_call_00265d68(void * p0);
extern void r8u_call_00272aa0(void * p0);
extern u32 r8u_call_00272f20(void * p0, u32 p1);
extern u32 r8u_call_00277fd0(void * p0, void * p1, void * p2);
extern void r8u_call_00331254(u32 p0, u32 p1, u32 p2);
extern u32 r8u_call_00332170(void * p0, void * p1, u32 p2);
extern u32 r8u_call_0035c804(u32 p0, u32 p1);
extern void r8u_call_0038142c(void * p0, void * p1);
extern void r8u_call_00381eb8(void * p0, void * p1, void * p2);
extern void r8u_call_003ecf4c(u32 p0, u32 p1, void * p2);
extern u8 r8u_data_004a03f8[];
extern u8 r8u_data_004a0408[];
extern u8 r8u_data_004a0410[];
extern u8 r8u_data_004a0420[];
extern u8 r8u_data_00570fd0[];

u32 r8u_fn_00194838(R8uV00194838_1 * value, void *object2)
{
    u32 tmp = 0;
    s32 tmp2 = 0;
    u32 tmp3 = 0;
    R8uV00194838_0 * tmp4 = 0;
    R8uV00194838_2 * ptr = 0;
    u32 tmp5 = 0;
    R8uV00194838_4 * ptr2 = 0;
    R8uV00194838_2 * ptr3 = 0;
    R8uV00194838_4 * ptr4 = 0;
    s32 tmp6 = 0;
    void * tmp7 = 0;
    u8 tmp8 = 0;
    u8 tmp9 = 0;
    u8 ptr5[2];
    void * tmp10 = 0;
    void * tmp11 = 0;
    u32 tmp12 = 0;
    u8 ptr6[4];
    void * tmp13 = 0;
    u8 ptr7[4];
    s32 tmp14 = 0;
    u32 tmp15 = 0;
    u32 tmp16 = 0;
    s32 tmp17 = 0;
    u32 tmp18 = 0;
    s32 tmp19 = 0;
    s32 tmp20 = 0;

    (void)tmp7;

    r8u_call_001fe218(value, object2);
    if (value->f_154 != 0) {
        r8u_call_00257930(value->f_154);
    }
    value->f_154 = 0;
    GT_STORE_P(value->f_130 , 0);
    r8u_call_00272aa0(&tmp14);
    r8u_call_00265b3c(ptr7,r8u_data_004a0408);
    r8u_call_00277fd0(value,&tmp14,ptr7);
    r8u_call_00265d68(ptr7);
    if (tmp14 != 0) {
        r8u_call_001fd338(&tmp13,&tmp14);
        GT_STORE_P(value->f_130 , tmp13);
        r8u_call_002579ec(&tmp13);
    }
    tmp4 = GT_LOAD_P(R8uV00194838_0, value->f_130);
    if (tmp4 != 0) {
        tmp4->f_e0 = tmp4->f_e0 | 0x2000000;
    }
    tmp20 = 0;
    tmp4 = (void *)(((u8 *)value)+ 0x150);
    ptr4 = (void *)((void *)(((u8 *)value)+ 0x170));
    do {
        tmp17 = tmp4->f_8;
        tmp18 = tmp4->f_c;
        tmp19 = tmp4->f_10;
        tmp20 = tmp20 + 1;
        tmp4->f_8 = 0;
        tmp4->f_c = 0;
        tmp4->f_10 = 0;
        tmp4 = (void *)(((u8 *)tmp4)+ 0xc);
        r8u_call_003ecf4c(tmp17,tmp18,ptr5);
        if (tmp17 != 0) {
            r8u_call_00331254(tmp17,((tmp19 - tmp17) >> 2) << 2,4);
        }
        ptr4->f_0 = 0;
        ptr4 = (void *)(((u32 *)ptr4)+ 1);
    }  while (tmp20 != 2);
    value->f_178 = 0x3f800000;
    value->f_12c =(( value->f_12c) & 0xffffffe3)| 0x10;
    value->f_17c = 0;
    r8u_call_00265b3c(ptr6,r8u_data_004a0410);
    r8u_call_00277fd0(value,(void *)(((u8 *)value)+ 0x180),ptr6);
    r8u_call_00265d68(ptr6);
    tmp4 = GT_LOAD_P(R8uV00194838_0, value->f_90);
    if (tmp4 != 0) {
        do {
            tmp = r8u_call_001d4374();
            tmp20 = r8u_call_00272f20(tmp4,tmp);
            if (tmp20 == 0) {
                tmp4 = GT_LOAD_P(R8uV00194838_0, tmp4->f_54);
            }  else {
                r8u_call_00381eb8(&tmp10,r8u_data_004a0420,&tmp9);
                tmp7 = tmp10;
                tmp5 = *(u32 *)(void *)((u8 *)(GT_LOAD_P(void, tmp4->f_78)) - 12);
                tmp15 = tmp5;
                ptr4 = (void *)((void *)(r8u_off((void *)(tmp10), -12)));
                tmp3 = *(u32 *)(void *)((u8 *)(tmp10) - 12);
                ptr2 = (R8uV00194838_4 *)&tmp16;
                if (tmp5 <= tmp3) {
                    ptr2 = (R8uV00194838_4 *)&tmp15;
                }
                tmp16 = tmp3;
                tmp2 = r8u_call_00332170(GT_LOAD_P(void, tmp4->f_78),tmp10,ptr2->f_0);
                tmp6 = tmp5 - tmp3;
                if (tmp2 != 0) {
                    tmp6 = tmp2;
                }
                if ((ptr4 != (void *)r8u_data_00570fd0) && (tmp20 = r8u_call_0035c804(r8u_ptr_word(tmp10) - 4,0xffffffff), tmp20 < 1) ) {
                    r8u_call_0038142c(ptr4,&tmp8);
                }
                if (tmp6 == 0) {
                    tmp11 = tmp4;
                    r8u_call_00257ab8(&tmp12,&tmp11);
                    if ((void *)((void *)(((u8 *)value)+ 0x184)) != (void *)&tmp12) {
                        r8u_call_00257ad8((void *)((void *)(((u8 *)value)+ 0x184)),tmp12);
                    }
                    r8u_call_002579ec(&tmp12);
                    ptr = GT_LOAD_P(R8uV00194838_2, value->f_184);
                    goto label_00194adc;
                }
                tmp4 = GT_LOAD_P(R8uV00194838_0, tmp4->f_54);
            }
        }  while (tmp4 != 0);
    }
    ptr = GT_LOAD_P(R8uV00194838_2, value->f_184);
    label_00194adc: if (ptr != 0) {
        r8u_vcfn_00194838_1(GT_LOAD_P(void, GT_LOAD_P(R8uV00194838_3, ptr->f_0)->f_198), ptr);
        ptr3 = GT_LOAD_P(R8uV00194838_2, value->f_184);
        ptr = ptr3;
        if (ptr3 == 0) {
            r8u_call_00257b7c(r8u_data_004a03f8);
            ptr = GT_LOAD_P(R8uV00194838_2, value->f_184);
        }
        value->f_188 = ptr3->f_9c;
        if (ptr == 0) {
            r8u_call_00257b7c(r8u_data_004a03f8);
        }
        r8u_vcfn_00194838_2(GT_LOAD_P(void, GT_LOAD_P(R8uV00194838_3, ptr->f_0)->f_1b8), ptr);
    }
    return r8u_call_002579ec(&tmp14);
}