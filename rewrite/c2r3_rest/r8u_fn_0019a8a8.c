/* GT PSP EBOOT 0x0019a8a8 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern float r8u_call_001990c8(u32 p0);
extern void r8u_call_001990d0(float p0, u32 p1);
extern void r8u_call_00199d60(void * p0, u32 p1);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_00257b7c(void * p0);
extern void r8u_call_00283eec(void *out_slot, float value);
extern u8 r8u_data_004a085c[];
extern u8 r8u_data_004a096c[];
extern GT_PTR32(void) r8u_scalar_00000000;

void r8u_fn_0019a8a8(void * self, u32 value2, s32 value3, R8uV0019a8a8_1 * fourth)
{
    R8uV0019a8a8_0 * tmp = 0;
    R8uV0019a8a8_1 * ptr = 0;
    float tmp2 = 0.0f;
    u32 tmp3 = 0;
    s32 ptr2[3];

    if (value3 == 0) {
        r8u_call_00199d60(ptr2, value2);
        if (ptr2[0] == 0) {
            r8u_call_00257b7c(r8u_data_004a096c);
        }
        tmp2 = r8u_call_001990c8(ptr2[0]);
        r8u_call_00283eec(&tmp3, tmp2);
        if ((void *)self != (void *)&tmp3) {
            r8u_call_00257ad8(self,tmp3);
        }
        r8u_call_002579ec(&tmp3);
        r8u_call_002579ec(ptr2);
    }  else if (value3 == 1) {
        r8u_call_00199d60(ptr2, value2);
        if (ptr2[0] == 0) {
            r8u_call_00257b7c(r8u_data_004a096c);
            ptr = (void *)GT_LOAD_P(void, fourth->f_0);
        }  else {
            ptr = (void *)GT_LOAD_P(void, fourth->f_0);
        }
        if (ptr == 0) {
            r8u_call_00257b7c(r8u_data_004a085c);
            tmp = GT_LOAD_P(void, r8u_scalar_00000000);
        }  else {
            tmp = GT_LOAD_P(void, ptr->f_0);
        }
        tmp2 = r8u_vcfn_0019a8a8_1(GT_LOAD_P(void, tmp->f_54), ptr);
        r8u_call_001990d0(tmp2,ptr2[0]);
        r8u_call_002579ec(ptr2);
    }
    return;
}