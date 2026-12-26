/* GT PSP EBOOT 0x0019affc - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern float r8u_call_001990a8(void * p0);
extern void r8u_call_001990b0(float p0, void * p1);
extern float r8u_call_00199144(void * p0);
extern void r8u_call_0019914c(float p0, u32 p1);
extern void r8u_call_00199d60(void * p0, u32 p1);
extern u32 r8u_call_002579ec(void * p0);
extern void r8u_call_00257a78(void * p0, void * p1);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_00257b7c(void * p0);
extern void r8u_call_00283eec(void *out_slot, float value);
extern void r8u_call_00294674(void * p0, u32 p1);
extern void r8u_call_00294a70(void * p0);
extern void r8u_call_0038603c(void * p0, void * p1, void * p2);
extern u8 r8u_data_004a085c[];
extern u8 r8u_data_004a096c[];
extern u8 r8u_data_004a0a04[];
extern GT_PTR32(void) r8u_scalar_00000000;

u32 r8u_fn_0019affc(s32 * self, u32 value2, s32 value3, u32 value4)
{
    R8uV0019affc_0 * tmp = 0;
    R8uV0019affc_1 * tmp2 = 0;
    void * tmp3 = 0;
    R8uV0019affc_4 * ptr = 0;
    float tmp4 = 0.0f;
    u8 ptr2[4];
    u8 ptr3[4];
    R8uV0019affc_4 * ptr4 = 0;
    R8uV0019affc_4 * ptr5 = 0;
    R8uV0019affc_4 * ptr6 = 0;
    s32 ptr7[3];

    if (value3 < 1) {
        r8u_call_00199d60(&ptr6, value2);
        r8u_call_00294a70(ptr7);
        tmp = r8u_word_ptr(ptr7[0]);
        if (ptr7[0] == 0) {
            r8u_call_00257b7c(r8u_data_004a0a04);
        }
        ptr = ptr6;
        if (ptr6 == 0) {
            r8u_call_00257b7c(r8u_data_004a096c);
        }
        tmp4 = r8u_call_001990a8(ptr);
        r8u_call_00283eec(ptr3, tmp4);
        tmp2 = GT_LOAD_P(R8uV0019affc_1, tmp->f_18);
        if (tmp2 == GT_LOAD_P(void, tmp->f_1c)) {
            r8u_call_0038603c((void *)(((u8 *)tmp)+ 0x14),tmp2,ptr3);
        }  else {
            tmp3 = 0;
            if (tmp2 != 0) {
                r8u_call_00257a78(tmp2,ptr3);
                tmp3 = GT_LOAD_P(R8uV0019affc_1, tmp->f_18);
            }
            GT_STORE_P(tmp->f_18 , (void *)(((u8 *)tmp3)+ 4));
        }
        r8u_call_002579ec(ptr3);
        tmp = r8u_word_ptr(ptr7[0]);
        ptr = ptr6;
        if (ptr7[0] == 0) {
            r8u_call_00257b7c(r8u_data_004a0a04);
            ptr = ptr6;
        }
        if (ptr == 0) {
            r8u_call_00257b7c(r8u_data_004a096c);
        }
        tmp4 = r8u_call_00199144(ptr);
        r8u_call_00283eec(ptr2, tmp4);
        tmp2 = GT_LOAD_P(R8uV0019affc_1, tmp->f_18);
        if (tmp2 == GT_LOAD_P(void, tmp->f_1c)) {
            r8u_call_0038603c((void *)(((u8 *)tmp)+ 0x14),tmp2,ptr2);
        }  else {
            tmp3 = 0;
            if (tmp2 != 0) {
                r8u_call_00257a78(tmp2,ptr2);
                tmp3 = GT_LOAD_P(R8uV0019affc_1, tmp->f_18);
            }
            GT_STORE_P(tmp->f_18 , (void *)(((u8 *)tmp3)+ 4));
        }
        r8u_call_002579ec(ptr2);
        if (self != (void *)ptr7) {
            r8u_call_00257ad8(self,ptr7[0]);
        }
        r8u_call_002579ec(ptr7);
        return r8u_call_002579ec(&ptr6);
    }  else {
        r8u_call_00199d60(ptr7, value2);
        r8u_call_00294674(&ptr6,value4);
        tmp = r8u_word_ptr(ptr7[0]);
        if (ptr7[0] == 0) {
            r8u_call_00257b7c(r8u_data_004a096c);
        }
        ptr = ptr6;
        if (ptr6 == 0) {
            r8u_call_00257b7c(r8u_data_004a0a04);
            tmp2 = GT_LOAD_P(void, r8u_scalar_00000000);
        }  else {
            tmp2 = (R8uV0019affc_1 *)GT_LOAD_P(R8uV0019affc_0, ptr6->f_0);
        }
        r8u_vcfn_0019affc_1(GT_LOAD_P(void, tmp2->f_84), &ptr5, ptr, 0);
        if (ptr5 == 0) {
            r8u_call_00257b7c(r8u_data_004a085c);
            tmp2 = GT_LOAD_P(void, r8u_scalar_00000000);
        }  else {
            tmp2 = (R8uV0019affc_1 *)GT_LOAD_P(R8uV0019affc_0, ptr5->f_0);
        }
        tmp4 = r8u_vcfn_0019affc_2(GT_LOAD_P(void, tmp2->f_54), ptr5);
        r8u_call_001990b0(tmp4,tmp);
        r8u_call_002579ec(&ptr5);
        ptr = ptr6;
        if (ptr7[0] == 0) {
            r8u_call_00257b7c(r8u_data_004a096c);
            ptr = ptr6;
        }
        if (ptr == 0) {
            r8u_call_00257b7c(r8u_data_004a0a04);
            tmp = GT_LOAD_P(void, r8u_scalar_00000000);
        }  else {
            tmp = GT_LOAD_P(R8uV0019affc_0, ptr->f_0);
        }
        r8u_vcfn_0019affc_3(GT_LOAD_P(void, tmp->f_84), &ptr4, ptr, 1);
        if (ptr4 == 0) {
            r8u_call_00257b7c(r8u_data_004a085c);
            tmp = GT_LOAD_P(void, r8u_scalar_00000000);
        }  else {
            tmp = GT_LOAD_P(R8uV0019affc_0, ptr4->f_0);
        }
        tmp4 = r8u_vcfn_0019affc_4(GT_LOAD_P(void, tmp->f_54), ptr4);
        r8u_call_0019914c(tmp4,ptr7[0]);
        r8u_call_002579ec(&ptr4);
        r8u_call_002579ec(&ptr6);
        return r8u_call_002579ec(ptr7);
    }
}