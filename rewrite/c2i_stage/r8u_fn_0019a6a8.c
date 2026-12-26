/* GT PSP EBOOT 0x0019a6a8 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_call_00199044(u32 p0);
extern void r8u_call_00199050(u32 p0, u32 p1);
extern void r8u_call_00199d60(void * p0, u32 p1);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_00257b7c(void * p0);
extern void r8u_call_00281b1c(void * p0, u32 p1);
extern u8 r8u_data_004a085c[];
extern u8 r8u_data_004a096c[];
extern GT_PTR32(void) r8u_scalar_00000000;

void r8u_fn_0019a6a8(void * self, u32 value2, s32 value3, R8uV0019a6a8_1 * fourth)
{
    u32 tmp = 0;
    R8uV0019a6a8_0 * tmp2 = 0;
    R8uV0019a6a8_1 * ptr = 0;
    u32 tmp3 = 0;
    s32 ptr2[3];
    s32 tmp4 = 0;

    if (value3 == 0) {
        r8u_call_00199d60(ptr2, value2);
        if (ptr2[0] == 0) {
            r8u_call_00257b7c(r8u_data_004a096c);
        }
        tmp = r8u_call_00199044(ptr2[0]);
        r8u_call_00281b1c(&tmp3,tmp);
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
            tmp2 = GT_LOAD_P(void, r8u_scalar_00000000);
        }  else {
            tmp2 = GT_LOAD_P(void, ptr->f_0);
        }
        tmp4 = r8u_vcfn_0019a6a8_1(GT_LOAD_P(void, tmp2->f_3c), ptr);
        r8u_call_00199050(ptr2[0],tmp4 != 0);
        r8u_call_002579ec(ptr2);
    }
    return;
}