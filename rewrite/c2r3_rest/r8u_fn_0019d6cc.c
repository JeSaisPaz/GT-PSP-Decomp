/* GT PSP EBOOT 0x0019d6cc - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_0018282c(u32 p0, u32 p1);
extern u32 r8u_call_00183a74(u32 p0, void * p1);
extern u32 r8u_call_00332170(void * p0, void * p1, u32 p2);
extern u32 r8u_call_0035c804(void * p0, u32 p1);
extern void r8u_call_0038142c(void * p0, void * p1);
extern void r8u_call_00381eb8(void * p0, void * p1, void * p2);
extern void r8u_call_00384f44(void * p0, void * p1);
extern u8 r8u_data_004a0a7c[];
extern u8 r8u_data_004a0af4[];
extern u8 r8u_data_00570fd0[];
extern u8 r8u_data_00570fdc[];

void r8u_fn_0019d6cc(R8uV0019d6cc_1 * value, u32 value2)
{
    int tmp = 0;
    void * tmp2 = 0;
    void * tmp3 = 0;
    void * tmp4 = 0;
    u32 tmp5 = 0;
    u32 tmp6 = 0;
    R8uV0019d6cc_3 * ptr = 0;
    u32 * ptr2 = 0;
    u8 tmp7 = 0;
    u8 tmp8 = 0;
    u8 tmp9 = 0;
    u8 tmp10 = 0;
    u8 tmp11 = 0;
    u8 tmp12 = 0;
    u8 ptr3[2];
    void * tmp13 = 0;
    void * tmp14 = 0;
    void * tmp15 = 0;
    void * tmp16 = 0;
    u32 tmp17 = 0;
    u32 tmp18 = 0;
    GT_PTR32(unsigned char) ptr4[4];
    s32 tmp19 = 0;
    s32 tmp20 = 0;

    (void)tmp2;

    r8u_call_00384f44(&tmp16,(void *)(((u8 *)value)+ 4));
    r8u_call_00381eb8(&tmp14,r8u_data_004a0a7c,ptr3);
    tmp6 = *(u32 *)(void *)((u8 *)(tmp16) - 12);
    tmp18 = tmp6;
    tmp5 = *(u32 *)(void *)((u8 *)(tmp14) - 12);
    tmp17 = tmp5;
    ptr = (R8uV0019d6cc_3 *)&tmp17;
    if (tmp6 <= tmp5) {
        ptr = (R8uV0019d6cc_3 *)&tmp18;
    }
    tmp19 = r8u_call_00332170(tmp16,tmp14,ptr->f_0);
    tmp20 = tmp6 - tmp5;
    if (tmp19 != 0) {
        tmp20 = tmp19;
    }
    if (((void *)((void *)(r8u_off((void *)(tmp14), -12))) != (void *)r8u_data_00570fd0) && (tmp19 = r8u_call_0035c804((void *)(r8u_off((void *)(tmp14), -4)),0xffffffff), tmp19 < 1)) {
        r8u_call_0038142c((void *)((void *)(r8u_off((void *)(tmp14), -12))),&tmp12);
    }
    tmp = 1;
    if (tmp20 != 0) {
        r8u_call_00384f44(&tmp15,(void *)(((u8 *)value)+ 4));
        r8u_call_00381eb8(&tmp13,r8u_data_004a0af4,&tmp11);
        tmp4 = tmp15;
        tmp6 = *(u32 *)(void *)((u8 *)(tmp15) - 12);
        tmp17 = tmp6;
        tmp5 = *(u32 *)(void *)((u8 *)(tmp13) - 12);
        ptr = (R8uV0019d6cc_3 *)&tmp18;
        if (tmp6 <= tmp5) {
            ptr = (R8uV0019d6cc_3 *)&tmp17;
        }
        tmp18 = tmp5;
        tmp3 = r8u_word_ptr(r8u_call_00332170(tmp15,tmp13,ptr->f_0));
        tmp19 = tmp6 - tmp5;
        if (tmp3 != 0) {
            tmp19 = r8u_ptr_word(tmp3);
        }
        if ((void *)((void *)(r8u_off((void *)(tmp13), -12))) != (void *)r8u_data_00570fd0) {
            tmp20 = r8u_call_0035c804((void *)(r8u_off((void *)(tmp13), -4)),0xffffffff);
            if (tmp20 < 1) {
                r8u_call_0038142c((void *)((void *)(r8u_off((void *)(tmp13), -12))),&tmp10);
                tmp4 = tmp15;
            }  else {
                tmp4 = tmp15;
            }
        }
        tmp = tmp19 == 0;
        if (((void *)((void *)(r8u_off((void *)(tmp4), -12))) != (void *)r8u_data_00570fd0) && (tmp19 = r8u_call_0035c804((void *)(r8u_off((void *)(tmp4), -4)),0xffffffff), tmp19 < 1)) {
            r8u_call_0038142c((void *)((void *)(r8u_off((void *)(tmp4), -12))),&tmp9);
        }
    }
    if (((void *)((void *)(r8u_off((void *)(tmp16), -12))) != (void *)r8u_data_00570fd0) && (tmp20 = r8u_call_0035c804((void *)(r8u_off((void *)(tmp16), -4)),0xffffffff), tmp20 < 1)) {
        r8u_call_0038142c((void *)((void *)(r8u_off((void *)(tmp16), -12))),&tmp8);
    }
    if (tmp) {
        GT_STORE_P(ptr4[0], r8u_data_00570fdc);
        r8u_call_00183a74(value2,ptr4);
        while ((tmp20 = r8u_call_00183a74(value2,ptr4), tmp20 != -1 && (tmp20 != 0x7d))) {
            tmp20 = r8u_vcfn_0019d6cc_1(GT_LOAD_P(void, GT_LOAD_P(R8uV0019d6cc_2, *GT_LOAD_P(u32, value->f_c))->f_8), GT_LOAD_P(R8uV0019d6cc_2, value->f_c), value2, ptr4);
            if (tmp20 == 0) {
                r8u_call_0018282c(value2,0);
            }
        }
        ptr2 = (void *)(GT_LOAD_P(u8, ptr4[0]) + -0xc);
        if ((ptr2 != (void *)r8u_data_00570fd0) && (tmp20 = r8u_call_0035c804(GT_LOAD_P(u8, ptr4[0]) + -4,0xffffffff), tmp20 < 1)) {
            r8u_call_0038142c(ptr2,&tmp7);
        }
    }
    return;
}