/* GT PSP EBOOT 0x00192df4 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_00165244(void * p0, u32 p1);
extern void r8u_call_00192570(void * p0, u32 p1);
extern void r8u_call_001926dc(u32 p0, u32 p1, void * p2, void * p3);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_00257b7c(void * p0);
extern void r8u_call_00283eec(void *out_slot, float value);
extern void r8u_call_00294c1c(void * p0, u32 p1);
extern u8 r8u_data_004a02e0[];
extern u8 r8u_data_004a03bc[];
extern GT_PTR32(void) r8u_scalar_00000000;

void r8u_fn_00192df4(R8uV00192df4_1 * self, u32 value2, s32 value3, u32 value4)
{
    R8uV00192df4_0 * tmp = 0;
    u8 * ptr = 0;
    R8uV00192df4_1 * ptr2 = 0;
    u8 ptr3[4];
    u8 ptr4[4];
    u32 tmp2 = 0;
    s32 tmp3 = 0;
    u32 tmp4 = 0;
    u32 tmp5 = 0;
    u8 ptr5[8];

    if (value3 == 1) {
        r8u_call_00165244(&tmp4,value4);
        r8u_call_00192570(&tmp3,value2);
        if (tmp3 == 0) {
            r8u_call_00257b7c(r8u_data_004a03bc);
        }
        r8u_call_001926dc(tmp3,tmp4,&tmp5,ptr5);
        r8u_call_002579ec(&tmp3);
        r8u_call_00294c1c(&tmp2,2);
        if (self != (void *)&tmp2) {
            r8u_call_00257ad8(self,tmp2);
        }
        r8u_call_002579ec(&tmp2);
        ptr2 = (void *)GT_LOAD_P(void, self->f_0);
        if (ptr2 == 0) {
            r8u_call_00257b7c(r8u_data_004a02e0);
            tmp = GT_LOAD_P(void, r8u_scalar_00000000);
        }  else {
            tmp = GT_LOAD_P(void, ptr2->f_0);
        }
        ptr = GT_LOAD_P(void, tmp->f_88);
        r8u_call_00283eec(ptr4, gt_fpu_from_bits(tmp5));
        r8u_vcfn_00192df4_1(ptr, ptr2, 0, ptr4);
        r8u_call_002579ec(ptr4);
        ptr2 = (void *)GT_LOAD_P(void, self->f_0);
        if (ptr2 == 0) {
            r8u_call_00257b7c(r8u_data_004a02e0);
            tmp = GT_LOAD_P(void, r8u_scalar_00000000);
        }  else {
            tmp = GT_LOAD_P(void, ptr2->f_0);
        }
        ptr = GT_LOAD_P(void, tmp->f_88);
        r8u_call_00283eec(ptr3, gt_fpu_from_bits(tmp5));
        r8u_vcfn_00192df4_2(ptr, ptr2, 1, ptr3);
        r8u_call_002579ec(ptr3);
        r8u_call_002579ec(&tmp4);
    }
    return;
}