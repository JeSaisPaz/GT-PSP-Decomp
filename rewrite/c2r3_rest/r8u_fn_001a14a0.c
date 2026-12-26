/* GT PSP EBOOT 0x001a14a0 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257a78(void * p0, void * p1);
extern void r8u_call_00257ab8(void * p0, void * p1);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern u32 r8u_call_00332170(void * p0, void * p1, u32 p2);
extern u32 r8u_call_0035c804(void * p0, u32 p1);
extern void r8u_call_0038142c(void * p0, void * p1);
extern void r8u_call_00384f44(void * p0, void * p1);
extern u32 r8u_call_003f2308(u32 p0, void * p1);
extern u32 r8u_call_003f23a8(u32 p0, void * p1);
extern u32 r8u_call_003f36a8(u32 p0, u32 p1, void * p2);
extern u8 r8u_data_004f2ed8[];
extern u8 r8u_data_00570fd0[];

void r8u_fn_001a14a0(void * value, R8uV001a14a0_1 * other, R8uV001a14a0_2 * third)
{
    R8uV001a14a0_0 * tmp = 0;
    s32 tmp2 = 0;
    R8uV001a14a0_3 * ptr = 0;
    u32 tmp3 = 0;
    s32 tmp4 = 0;
    u32 tmp5 = 0;
    s32 tmp6 = 0;
    u8 ptr2[4];
    u8 ptr3[4];
    u32 tmp7 = 0;
    u32 tmp8 = 0;
    u32 pair[2] = {0, 0}; /* the key string and its object */
    s32 tmp10 = 0;

    if (third->f_0 == 0) {
        return;
    }
    tmp6 = r8u_ptr_word((void *)(((u8 *)value)+ 0x16c));
    tmp10 = r8u_call_003f23a8(tmp6, other);
    if ((void *)(((u8 *)value)+ 0x170 ) != r8u_word_ptr(tmp10)) {
        return;
    }
    tmp10 = r8u_call_003f2308(tmp6,other);
    if ((void *)(((u8 *)value)+ 0x170 ) != r8u_word_ptr(tmp10)) {
        tmp = (R8uV001a14a0_0 *)r8u_word_ptr(tmp10);
        tmp3 = *(u32 *)(void *)((u8 *)(GT_LOAD_P(void, other->f_0)) - 12);
        tmp7 = tmp3;
        tmp5 = *(u32 *)(void *)((u8 *)(GT_LOAD_P(void, tmp->f_10)) - 12);
        ptr = (R8uV001a14a0_3 *)&tmp8;
        if (tmp3 <= tmp5) {
            ptr = (R8uV001a14a0_3 *)&tmp7;
        }
        tmp8 = tmp5;
        tmp2 = r8u_call_00332170(GT_LOAD_P(void, other->f_0),GT_LOAD_P(void, tmp->f_10),ptr->f_0);
        tmp4 = tmp3 - tmp5;
        if (tmp2 != 0) {
            tmp4 = tmp2;
        }
        if (-1 < tmp4) goto label_001a15dc;
    }
    r8u_call_00257ab8(ptr3,r8u_data_004f2ed8);
    r8u_call_00384f44(pair,other);
    r8u_call_00257a78(pair + 1,ptr3);
    tmp10 = r8u_call_003f36a8(tmp6,tmp10,pair);
    r8u_call_002579ec(pair + 1);
    if (((void *)((void *)(r8u_off(gt_ptr_from_u32(pair[0]), -12))) != (void *)r8u_data_00570fd0) && (tmp6 = r8u_call_0035c804((void *)(r8u_off(gt_ptr_from_u32(pair[0]), -4)),0xffffffff), tmp6 < 1)) {
        r8u_call_0038142c((void *)((void *)(r8u_off(gt_ptr_from_u32(pair[0]), -12))),ptr2);
    }
    r8u_call_002579ec(ptr3);
    label_001a15dc: if ((void *)third != r8u_word_ptr(tmp10 + 0x14)) {
        r8u_call_00257ad8(r8u_word_ptr(tmp10 + 0x14),third->f_0);
    }
    return;
}