/* GT PSP EBOOT 0x00188c60 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern float r8u_call_0017f3ac(u32 p0);
extern void r8u_call_001856cc(void * p0, u32 p1);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_00257b7c(void * p0);
extern void r8u_call_00283eec(void *out_slot, float value);
extern u8 r8u_data_0049f9e8[];
extern u8 r8u_data_0049f9f0[];
extern GT_PTR32(void) r8u_scalar_00000000;

void r8u_fn_00188c60(u32 * self, u32 value2, s32 value3, R8uV00188c60_1 * fourth)
{
    R8uV00188c60_0 * tmp = 0;
    R8uV00188c60_1 * ptr = 0;
    float tmp2 = 0.0f;
    s32 tmp3 = 0;
    s32 tmp4 = 0;
    u32 ptr2[2];

    if (value3 == 0) {
        r8u_call_001856cc(&tmp4, value2);
        if (tmp4 == 0) {
            r8u_call_00257b7c(r8u_data_0049f9f0);
        }
        tmp2 = r8u_call_0017f3ac(tmp4 + 0xf0);
        r8u_call_00283eec(ptr2, tmp2);
        if (self != (void *)ptr2) {
            r8u_call_00257ad8(self,ptr2[0]);
        }
        r8u_call_002579ec(ptr2);
        r8u_call_002579ec(&tmp4);
    }  else if (value3 == 1) {
        r8u_call_001856cc(&tmp3, value2);
        if (tmp3 == 0) {
            r8u_call_00257b7c(r8u_data_0049f9f0);
            ptr = (void *)GT_LOAD_P(void, fourth->f_0);
        }  else {
            ptr = (void *)GT_LOAD_P(void, fourth->f_0);
        }
        if (ptr == 0) {
            r8u_call_00257b7c(r8u_data_0049f9e8);
            tmp = GT_LOAD_P(void, r8u_scalar_00000000);
        }  else {
            tmp = GT_LOAD_P(void, ptr->f_0);
        }
        r8u_vcfn_00188c60_1(GT_LOAD_P(void, tmp->f_54), ptr);
        r8u_call_002579ec(&tmp3);
    }
    return;
}