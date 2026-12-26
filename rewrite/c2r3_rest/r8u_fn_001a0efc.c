/* GT PSP EBOOT 0x001a0efc - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_00257930(void *);
extern void r8u_call_00257a08(void * p0);
extern u32 r8u_call_00332170(void * p0, void * p1, u32 p2);
extern u32 r8u_call_0035c804(void * p0, u32 p1);
extern void r8u_call_0038142c(void * p0, void * p1);
extern void r8u_call_00384f44(void * p0, void * p1);
extern u32 r8u_call_003f2164(u32 p0, void * p1);
extern u32 r8u_call_003f2204(u32 p0, void *);
extern u32 r8u_call_003f30b4(u32 p0, u32 p1, void * p2);
extern u8 r8u_data_00570fd0[];

void r8u_fn_001a0efc(void * value, R8uV001a0efc_2 * other, R8uV001a0efc_2 * third)
{
    R8uV001a0efc_0 * tmp = 0;
    s32 tmp2 = 0;
    R8uV001a0efc_5 * ptr = 0;
    u32 tmp3 = 0;
    s32 tmp4 = 0;
    u32 tmp5 = 0;
    R8uV001a0efc_2 * ptr2 = 0;
    R8uV001a0efc_0 * tmp6 = 0;
    u8 ptr3[4];
    u32 tmp7 = 0;
    u32 tmp8 = 0;
    u32 pair[2] = {0, 0}; /* the key string and its object */
    s32 tmp11 = 0;
    s32 tmp12 = 0;
    void * tmpi = 0;

    if (GT_LOAD_P(void, third->f_0) == 0) {
        return;
    }
    tmp11 = r8u_ptr_word((void *)(((u8 *)value)+ 0x154));
    tmp12 = r8u_call_003f2204(tmp11, other);
    if ((void *)(((u8 *)value)+ 0x158 ) == r8u_word_ptr(tmp12)) {
        tmp12 = r8u_call_003f2164(tmp11,other);
        if (r8u_word_ptr(tmp12) == (void *)(((u8 *)value)+ 0x158)) {
            label_001a0fd0: r8u_call_00384f44(pair,other);
            pair[1] = 0;
            tmp12 = r8u_call_003f30b4(tmp11,tmp12,pair);
            if (pair[1] != 0) {
                r8u_call_00257930(gt_ptr_from_u32(pair[1]));
            }
            if (((void *)((void *)(r8u_off(gt_ptr_from_u32(pair[0]), -12))) != (void *)r8u_data_00570fd0) && (tmp11 = r8u_call_0035c804((void *)(r8u_off(gt_ptr_from_u32(pair[0]), -4)),0xffffffff), tmp11 < 1)) {
                r8u_call_0038142c((void *)((void *)(r8u_off(gt_ptr_from_u32(pair[0]), -12))),ptr3);
            }
            tmp6 = GT_LOAD_P(void, third->f_0);
        }  else {
            tmp = (R8uV001a0efc_0 *)r8u_word_ptr(tmp12);
            tmp3 = *(u32 *)(void *)((u8 *)(GT_LOAD_P(void, other->f_0)) - 12);
            tmp7 = tmp3;
            tmp5 = *(u32 *)(void *)((u8 *)(GT_LOAD_P(void, tmp->f_10)) - 12);
            ptr = (R8uV001a0efc_5 *)&tmp8;
            if (tmp3 <= tmp5) {
                ptr = (R8uV001a0efc_5 *)&tmp7;
            }
            tmp8 = tmp5;
            tmp2 = r8u_call_00332170(GT_LOAD_P(void, other->f_0),GT_LOAD_P(void, tmp->f_10),ptr->f_0);
            tmp4 = tmp3 - tmp5;
            if (tmp2 != 0) {
                tmp4 = tmp2;
            }
            if (tmp4 < 0) goto label_001a0fd0;
            tmp6 = GT_LOAD_P(void, third->f_0);
        }
        ptr2 = r8u_word_ptr(tmp12 + 0x14);
        tmp12 = 0;
        if (tmp6 != 0) goto label_001a1054;
    }  else {
        ptr2 = r8u_word_ptr(tmp12 + 0x14);
        tmp = (R8uV001a0efc_0 *)r8u_word_ptr(tmp12);
        if ((GT_LOAD_P(R8uV001a0efc_1, tmp->f_14) != 0) && (GT_LOAD_P(R8uV001a0efc_1, tmp->f_14)->f_4 != 0)) {
            return;
        }
        tmp6 = GT_LOAD_P(void, third->f_0);
        tmp12 = 0;
        if (tmp6 == 0) {
            tmp6 = GT_LOAD_P(void, ptr2->f_0);
            goto label_001a1064;
        }
        label_001a1054: r8u_call_00257a08(tmp6);
        tmpi = (void *)tmp6;
    }
    tmp6 = GT_LOAD_P(void, ptr2->f_0);
    label_001a1064: if (tmp6 == 0) {
        GT_STORE_P(ptr2->f_0 , tmpi);
    }  else {
        r8u_call_00257930(GT_LOAD_P(void, ptr2->f_0));
        GT_STORE_P(ptr2->f_0 , tmpi);
    }
    return;
}