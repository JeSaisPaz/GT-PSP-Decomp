/* GT PSP EBOOT 0x00187218 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001852ec(u32 p0, u32 p1);
extern void r8u_call_001856cc(void * p0, u32 p1);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_00257b7c(void * p0);
extern void r8u_call_00281b1c(void * p0, u32 p1);
extern u8 r8u_data_0049f9e8[];
extern u8 r8u_data_0049f9f0[];
extern GT_PTR32(void) r8u_scalar_00000000;

void r8u_fn_00187218(u32 * self, u32 value2, s32 value3, R8uV00187218_2 * fourth)
{
    s8 tmp = 0;
    R8uV00187218_0 * tmp2 = 0;
    R8uV00187218_2 * ptr = 0;
    s32 tmp3 = 0;
    R8uV00187218_1 * tmp4 = 0;
    u32 ptr2[2];
    s32 tmp5 = 0;

    if (value3 == 0) {
        r8u_call_001856cc(&tmp4, value2);
        if (tmp4 == 0) {
            r8u_call_00257b7c(r8u_data_0049f9f0);
            tmp = '(';
        }  else {
            tmp = tmp4->f_1e9;
        }
        r8u_call_00281b1c(ptr2,tmp != '\0');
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
            tmp2 = GT_LOAD_P(void, r8u_scalar_00000000);
        }  else {
            tmp2 = GT_LOAD_P(void, ptr->f_0);
        }
        tmp5 = r8u_vcfn_00187218_1(GT_LOAD_P(void, tmp2->f_3c), ptr);
        r8u_call_001852ec(tmp3,tmp5 != 0);
        r8u_call_002579ec(&tmp3);
    }
    return;
}