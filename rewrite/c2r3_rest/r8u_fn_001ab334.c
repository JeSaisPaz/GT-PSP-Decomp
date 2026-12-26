/* GT PSP EBOOT 0x001ab334 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001dbaac(u32 p0, void * p1, void * p2);
extern u32 r8u_call_00332170(void * p0, void * p1, u32 p2);
extern u32 r8u_call_0035c804(void * p0, u32 p1);
extern void r8u_call_0038142c(void * p0, void * p1);
extern void r8u_call_00381eb8(void * p0, void * p1, void * p2);
extern u8 r8u_data_004a110c[];
extern u8 r8u_data_004a1114[];
extern u8 r8u_data_004a111c[];
extern u8 r8u_data_004a1128[];
extern u8 r8u_data_00570fd0[];

void r8u_fn_001ab334(R8uV001ab334_0 * value, R8uV001ab334_1 * other)
{
    u8 tmp = 0;
    s32 tmp2 = 0;
    u32 tmp3 = 0;
    u32 tmp4 = 0;
    R8uV001ab334_2 * ptr = 0;
    s32 tmp5 = 0;
    u8 tmp6 = 0;
    u8 tmp7 = 0;
    u8 tmp8 = 0;
    u8 tmp9 = 0;
    u8 tmp10 = 0;
    u8 tmp11 = 0;
    u8 tmp12 = 0;
    u8 tmp13 = 0;
    void * tmp14 = 0;
    void * tmp15 = 0;
    void * tmp16 = 0;
    void * tmp17 = 0;
    s32 tmp18 = 0;
    s32 tmp19 = 0;
    u32 tmp20 = 0;
    u32 ptr2[3];

    if (value->f_c0 == 0) {
        return;
    }
    r8u_call_001dbaac(value->f_c0,&tmp18,&tmp19);
    r8u_call_00381eb8(&tmp17,r8u_data_004a110c,&tmp13);
    tmp4 = *(u32 *)(void *)((u8 *)(GT_LOAD_P(void, other->f_0)) - 12);
    ptr2[0] = tmp4;
    tmp3 = *(u32 *)(void *)((u8 *)(tmp17) - 12);
    tmp20 = tmp3;
    ptr = (R8uV001ab334_2 *)&tmp20;
    if (tmp4 <= tmp3) {
        ptr = (R8uV001ab334_2 *)ptr2;
    }
    tmp2 = r8u_call_00332170(GT_LOAD_P(void, other->f_0),tmp17,ptr->f_0);
    tmp5 = tmp4 - tmp3;
    if (tmp2 != 0) {
        tmp5 = tmp2;
    }
    if (((void *)((void *)(r8u_off((void *)(tmp17), -12))) != (void *)r8u_data_00570fd0) && (tmp2 = r8u_call_0035c804((void *)(r8u_off((void *)(tmp17), -4)),0xffffffff), tmp2 < 1)) {
        r8u_call_0038142c((void *)((void *)(r8u_off((void *)(tmp17), -12))),&tmp12);
    }
    if (tmp5 != 0) {
        r8u_call_00381eb8(&tmp16,r8u_data_004a111c,&tmp11);
        tmp4 = *(u32 *)(void *)((u8 *)(GT_LOAD_P(void, other->f_0)) - 12);
        tmp20 = tmp4;
        tmp3 = *(u32 *)(void *)((u8 *)(tmp16) - 12);
        ptr = (R8uV001ab334_2 *)ptr2;
        if (tmp4 <= tmp3) {
            ptr = (R8uV001ab334_2 *)&tmp20;
        }
        ptr2[0] = tmp3;
        tmp2 = r8u_call_00332170(GT_LOAD_P(void, other->f_0),tmp16,ptr->f_0);
        tmp5 = tmp4 - tmp3;
        if (tmp2 != 0) {
            tmp5 = tmp2;
        }
        if (((void *)((void *)(r8u_off((void *)(tmp16), -12))) != (void *)r8u_data_00570fd0) && (tmp2 = r8u_call_0035c804((void *)(r8u_off((void *)(tmp16), -4)),0xffffffff), tmp2 < 1)) {
            r8u_call_0038142c((void *)((void *)(r8u_off((void *)(tmp16), -12))),&tmp10);
        }
        if (tmp5 == 0) {
            tmp19 = 0;
            tmp18 = tmp18 + -1;
            goto label_001ab598;
        }
        r8u_call_00381eb8(&tmp15,r8u_data_004a1114,&tmp9);
        tmp4 = *(u32 *)(void *)((u8 *)(GT_LOAD_P(void, other->f_0)) - 12);
        ptr2[0] = tmp4;
        tmp3 = *(u32 *)(void *)((u8 *)(tmp15) - 12);
        ptr = (R8uV001ab334_2 *)&tmp20;
        if (tmp4 <= tmp3) {
            ptr = (R8uV001ab334_2 *)ptr2;
        }
        tmp20 = tmp3;
        tmp2 = r8u_call_00332170(GT_LOAD_P(void, other->f_0),tmp15,ptr->f_0);
        tmp5 = tmp4 - tmp3;
        if (tmp2 != 0) {
            tmp5 = tmp2;
        }
        if (((void *)((void *)(r8u_off((void *)(tmp15), -12))) != (void *)r8u_data_00570fd0) && (tmp2 = r8u_call_0035c804((void *)(r8u_off((void *)(tmp15), -4)),0xffffffff), tmp2 < 1)) {
            r8u_call_0038142c((void *)((void *)(r8u_off((void *)(tmp15), -12))),&tmp8);
        }
        if (tmp5 == 0) {
            tmp18 = 0;
            tmp19 = tmp19 + -1;
            goto label_001ab598;
        }
        r8u_call_00381eb8(&tmp14,r8u_data_004a1128,&tmp7);
        tmp4 = *(u32 *)(void *)((u8 *)(GT_LOAD_P(void, other->f_0)) - 12);
        tmp20 = tmp4;
        tmp3 = *(u32 *)(void *)((u8 *)(tmp14) - 12);
        ptr = (R8uV001ab334_2 *)ptr2;
        if (tmp4 <= tmp3) {
            ptr = (R8uV001ab334_2 *)&tmp20;
        }
        ptr2[0] = tmp3;
        tmp2 = r8u_call_00332170(GT_LOAD_P(void, other->f_0),tmp14,ptr->f_0);
        tmp5 = tmp4 - tmp3;
        if (tmp2 != 0) {
            tmp5 = tmp2;
        }
        if (((void *)((void *)(r8u_off((void *)(tmp14), -12))) != (void *)r8u_data_00570fd0) && (tmp2 = r8u_call_0035c804((void *)(r8u_off((void *)(tmp14), -4)),0xffffffff), tmp2 < 1)) {
            r8u_call_0038142c((void *)((void *)(r8u_off((void *)(tmp14), -12))),&tmp6);
        }
        if (tmp5 == 0) {
            tmp18 = tmp18 + -1;
            tmp19 = tmp19 + -1;
            goto label_001ab598;
        }
    }
    tmp18 = 0;
    tmp19 = 0;
    label_001ab598: if (tmp18 == value->f_f0) {
        if (tmp19 == value->f_f4) {
            return;
        }
        tmp = value->f_fa;
    }  else {
        tmp = value->f_fa;
    }
    value->f_f0 = tmp18;
    value->f_fb = tmp ^ 1;
    value->f_f4 = tmp19;
    return;
}