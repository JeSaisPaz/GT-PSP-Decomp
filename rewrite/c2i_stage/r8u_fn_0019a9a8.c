/* GT PSP EBOOT 0x0019a9a8 - translated from EBOOT decompilation */
#include "c2r3_rest.h"
#include "../include/gt_fpu.h"

extern float r8u_call_00199064(u32 p0);
extern void r8u_call_0019906c(float p0, u32 p1);
extern void r8u_call_00199d60(void * p0, u32 p1);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_00257b7c(void * p0);
extern void r8u_call_00281b1c(void * p0, s32 p1);
extern u8 r8u_data_004a085c[];
extern u8 r8u_data_004a096c[];
extern GT_PTR32(void) r8u_scalar_00000000;

void r8u_fn_0019a9a8(u32 * self, u32 value2, s32 value3, R8uV0019a9a8_1 * fourth)
{
    R8uV0019a9a8_0 * tmp = 0;
    R8uV0019a9a8_1 * ptr = 0;
    float tmp2 = 0;
    float tmp3 = 0.0f;
    u32 tmp4 = 0;
    u32 tmp5 = 0;
    s32 tmp6 = 0;
    s32 tmp7 = 0;

    if (value3 == 0) {
        r8u_call_00199d60(&tmp6, value2);
        if (tmp6 == 0) {
            r8u_call_00257b7c(r8u_data_004a096c);
        }
        tmp2 = (float)r8u_call_00199064(tmp6);
        r8u_call_002579ec(&tmp6);
        if (0.0f <= tmp2) {
            r8u_call_00281b1c(&tmp5,(s32)(tmp2 + 0.5f));
            if (self != (void *)&tmp5) {
                r8u_call_00257ad8(self,tmp5);
            }
            r8u_call_002579ec(&tmp5);
        }  else {
            r8u_call_00281b1c(&tmp4,(s32)(tmp2 - 0.5f));
            if (self != (void *)&tmp4) {
                r8u_call_00257ad8(self,tmp4);
            }
            r8u_call_002579ec(&tmp4);
        }
    }  else if (value3 == 1) {
        r8u_call_00199d60(&tmp7, value2);
        if (tmp7 == 0) {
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
        tmp3 = r8u_vcfn_0019a9a8_1(GT_LOAD_P(void, tmp->f_54), ptr);
        r8u_call_0019906c(tmp3,tmp7);
        r8u_call_002579ec(&tmp7);
    }
    return;
}