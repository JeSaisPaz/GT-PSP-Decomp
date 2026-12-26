/* GT PSP EBOOT 0x001a10a0 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void * r8u_call_001a01a8(void * p0, void * p1, void * p2);
extern void * r8u_call_001a0284(void * p0, void * p1, void * p2);
extern void r8u_call_001a0efc(void * p0, void * p1, void * p2);
extern void r8u_call_001e0c2c(void * p0, void * p1);
extern void r8u_call_001f12bc(void * p0, void * p1);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ab8(void * p0, void * p1);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_00257b7c(void * p0);
extern u32 r8u_call_0033144c(u32 p0);
extern u32 r8u_call_00332170(void * p0, void * p1, u32 p2);
extern u32 r8u_call_0035c804(void * p0, u32 p1);
extern void r8u_call_0038142c(void * p0, void * p1);
extern void r8u_call_00381eb8(void * p0, void * p1, void * p2);
extern u32 r8u_scalar_00000010;
extern u32 r8u_scalar_00000011;
extern u8 r8u_data_004a0ef8[];
extern u8 r8u_data_004a0f08[];
extern u8 r8u_data_004f2ed8[];
extern u8 r8u_data_00570fd0[];
extern GT_PTR32(void) r8u_scalar_00000000;

void * r8u_fn_001a10a0(R8uV001a10a0_1 * self, R8uV001a10a0_3 * value2, R8uV001a10a0_1 * third, u32 value4_word, u32 value5_word, u32 value6_word)
{
    u8 value4 = (u8) value4_word;
    u8 value5 = (u8) value5_word;
    u8 value6 = (u8) value6_word;
    u32 tmp = 0;
    R8uV001a10a0_0 * tmp2 = 0;
    R8uV001a10a0_0 * tmp3 = 0;
    u32 tmp4 = 0;
    R8uV001a10a0_5 * ptr = 0;
    R8uV001a10a0_1 * ptr2 = 0;
    u8 tmp5 = 0;
    u8 ptr3[3];
    void * tmp6 = 0;
    s32 tmp7 = 0;
    s32 tmp8 = 0;
    s32 tmp9 = 0;
    u32 tmp10 = 0;
    u32 ptr4[2];
    u32 tmp11 = 0;
    s32 tmp12 = 0;
    s32 tmp13 = 0;

    (void)tmp2;

    r8u_call_00257ab8(self,r8u_data_004f2ed8);
    if (value6 == '\0') {
        tmp = value2->f_138;
    }  else {
        tmp3 = r8u_call_001a01a8(value2,self,third);
        if (tmp3 != 0) {
            return self;
        }
        tmp3 = r8u_call_001a0284(value2,self,third);
        if (tmp3 != 0) {
            return self;
        }
        tmp = value2->f_138;
    }
    tmp11 = 0;
    if ((tmp & 2) != 0) {
        tmp11 = r8u_call_0033144c(0xfffffff0);
    }
    r8u_call_00381eb8(&tmp6,r8u_data_004a0ef8,ptr3);
    tmp4 = *(u32 *)(void *)((u8 *)(GT_LOAD_P(R8uV001a10a0_2, third->f_0)) - 12);
    tmp10 = tmp4;
    tmp = *(u32 *)(void *)((u8 *)(tmp6) - 12);
    ptr = (R8uV001a10a0_5 *)ptr4;
    if (tmp4 <= tmp) {
        ptr = (R8uV001a10a0_5 *)&tmp10;
    }
    ptr4[0] = tmp;
    tmp12 = r8u_call_00332170(GT_LOAD_P(R8uV001a10a0_2, third->f_0),tmp6,ptr->f_0);
    tmp3 = r8u_word_ptr(tmp4 - tmp);
    if (tmp12 != 0) {
        tmp3 = r8u_word_ptr(tmp12);
    }
    if (((void *)((void *)(r8u_off((void *)(tmp6), -12))) != (void *)r8u_data_00570fd0) && (tmp12 = r8u_call_0035c804((void *)(r8u_off((void *)(tmp6), -4)),0xffffffff), tmp12 < 1)) {
        r8u_call_0038142c((void *)((void *)(r8u_off((void *)(tmp6), -12))),&tmp5);
    }
    ptr2 = (R8uV001a10a0_1 *)&tmp8;
    if (tmp3 == 0) {
        ptr2 = (R8uV001a10a0_1 *)&tmp9;
        r8u_call_001f12bc(ptr2,value2);
        if (self != ptr2) {
            r8u_call_00257ad8(self,tmp9);
        }
    }  else {
        r8u_call_001e0c2c(ptr2,value2);
        if (self != ptr2) {
            r8u_call_00257ad8(self,tmp8);
        }
    }
    r8u_call_002579ec(ptr2);
    if (GT_LOAD_P(R8uV001a10a0_2, self->f_0) == 0) {
        r8u_call_00257b7c(r8u_data_004a0f08);
        r8u_scalar_00000010 = value4;
    }  else {
        GT_LOAD_P(R8uV001a10a0_2, self->f_0)->f_10 = value4;
    }
    if (GT_LOAD_P(R8uV001a10a0_2, self->f_0) == 0) {
        r8u_call_00257b7c(r8u_data_004a0f08);
        r8u_scalar_00000011 = value5;
    }  else {
        GT_LOAD_P(R8uV001a10a0_2, self->f_0)->f_11 = value5;
    }
    ptr2 = (void *)GT_LOAD_P(R8uV001a10a0_2, self->f_0);
    if (ptr2 == 0) {
        r8u_call_00257b7c(r8u_data_004a0f08);
        tmp3 = GT_LOAD_P(void, r8u_scalar_00000000);
    }  else {
        tmp3 = (R8uV001a10a0_0 *)GT_LOAD_P(R8uV001a10a0_2, ptr2->f_0);
    }
    tmp13 = r8u_vcfn_001a10a0_1(GT_LOAD_P(void, tmp3->f_18), ptr2, third);
    if (tmp13 == 0) {
        r8u_call_00257ab8(&tmp7,r8u_data_004f2ed8);
        if (self != (void *)&tmp7) {
            r8u_call_00257ad8(self,tmp7);
        }
        r8u_call_002579ec(&tmp7);
        value6 = '\0';
        tmp = value2->f_138;
    }  else {
        tmp = value2->f_138;
    }
    if ((tmp & 2) != 0) {
        r8u_call_0033144c(tmp11);
    }
    if (value6 != '\0') {
        r8u_call_001a0efc(value2,third,self);
    }
    return self;
}