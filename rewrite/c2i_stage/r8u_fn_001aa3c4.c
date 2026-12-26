/* GT PSP EBOOT 0x001aa3c4 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_00257930(void * p0);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_002740b0(void * p0);
extern void r8u_call_00331254(void * p0, u32 p1, u32 p2);
extern void r8u_call_003f4b48(void * p0, u32 p1, void * p2);
extern void r8u_call_003f4b64(void * p0);
extern void r8u_call_003f519c(void * p0, u32 p1, void * p2);
extern u8 r8u_data_004b7598[];

void r8u_fn_001aa3c4(R8uV001aa3c4_0 * self)
{
    void * tmp = 0;
    u8 tmp2 = 0;
    u8 tmp3 = 0;
    u8 tmp4 = 0;
    u8 ptr[13];

    GT_STORE_P(self->f_0 , r8u_data_004b7598);
    r8u_call_00331254(GT_LOAD_P(void, self->f_b0), 0, 0);
    r8u_call_00331254(GT_LOAD_P(void, self->f_58), 0, 0);
    r8u_call_003f4b64((void *)(((u32 *)self)+ 0x5e));
    r8u_call_003f519c(GT_LOAD_P(void, self->f_12c),self->f_130,ptr);
    tmp = GT_LOAD_P(void, self->f_12c);
    if (tmp != 0) {
        r8u_call_00331254(tmp,((self->f_134 - (s32) r8u_ptr_word(tmp)) >> 2) << 2,4);
    }
    r8u_call_002579ec((void *)(((u32 *)self)+ 0x2e));
    r8u_call_002579ec((void *)(((u32 *)self)+ 0x1a));
    if (self->f_54 == 0) {
        tmp = GT_LOAD_P(void, self->f_50);
    }  else {
        r8u_call_00257930(GT_LOAD_P(void, self->f_54));
        tmp = GT_LOAD_P(void, self->f_50);
    }
    if (tmp == 0) {
        tmp = GT_LOAD_P(void, self->f_4c);
    }  else {
        r8u_call_00257930(GT_LOAD_P(void, self->f_50));
        tmp = GT_LOAD_P(void, self->f_4c);
    }
    if (tmp == 0) {
        tmp = GT_LOAD_P(void, self->f_48);
    }  else {
        r8u_call_00257930(GT_LOAD_P(void, self->f_4c));
        tmp = GT_LOAD_P(void, self->f_48);
    }
    if (tmp == 0) {
        tmp = GT_LOAD_P(void, self->f_44);
    }  else {
        r8u_call_00257930(GT_LOAD_P(void, self->f_48));
        tmp = GT_LOAD_P(void, self->f_44);
    }
    if (tmp == 0) {
        tmp = GT_LOAD_P(void, self->f_40);
    }  else {
        r8u_call_00257930(GT_LOAD_P(void, self->f_44));
        tmp = GT_LOAD_P(void, self->f_40);
    }
    if (tmp != 0) {
        r8u_call_00257930(GT_LOAD_P(void, self->f_40));
    }
    r8u_call_003f4b48(GT_LOAD_P(void, self->f_30),self->f_34,&tmp4);
    tmp = GT_LOAD_P(void, self->f_30);
    if (tmp != 0) {
        r8u_call_00331254(tmp,((self->f_38 - (s32) r8u_ptr_word(tmp)) >> 2) << 2,4);
    }
    r8u_call_003f4b48(GT_LOAD_P(void, self->f_24),self->f_28,&tmp3);
    tmp = GT_LOAD_P(void, self->f_24);
    if (tmp != 0) {
        r8u_call_00331254(tmp,((self->f_2c - (s32) r8u_ptr_word(tmp)) >> 2) << 2,4);
    }
    r8u_call_003f4b48(GT_LOAD_P(void, self->f_18),self->f_1c,&tmp2);
    tmp = GT_LOAD_P(void, self->f_18);
    if (tmp != 0) {
        r8u_call_00331254(tmp,((self->f_20 - (s32) r8u_ptr_word(tmp)) >> 2) << 2,4);
    }
    r8u_call_002740b0(self);
    r8u_call_00331254(self,0x180,4);
    return;
}