/* GT PSP EBOOT 0x0019b4c8 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_00199d60(void * p0, u32 p1);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_00257b7c(void * p0);
extern void r8u_call_00281b1c(void * p0, u32 p1);
extern u8 r8u_data_004a085c[];
extern u8 r8u_data_004a096c[];
extern GT_PTR32(void) r8u_scalar_00000000;

void r8u_fn_0019b4c8(void * self, u32 value2, s32 value3, R8uV0019b4c8_1 * fourth)
{
    R8uV0019b4c8_0 * tmp = 0;
    u32 tmp2 = 0;
    R8uV0019b4c8_1 * ptr = 0;
    u32 tmp3 = 0;
    GT_PTR32(void) ptr2[3];
    s32 tmp4 = 0;

    if (value3 == 0) {
        r8u_call_00199d60(ptr2, value2);
        if (GT_LOAD_P(void, ptr2[0]) == 0) {
            r8u_call_00257b7c(r8u_data_004a096c);
            tmp2 = 0;
        }  else {
            tmp2 = *(u32 *)(void *)((u8 *)GT_LOAD_P(void, ptr2[0]) + 0x13c);
        }
        r8u_call_00281b1c(&tmp3,(tmp2 & 0xf) >> 3);
        if ((void *)self != (void *)&tmp3) {
            r8u_call_00257ad8(self,tmp3);
        }
        r8u_call_002579ec(&tmp3);
        r8u_call_002579ec(ptr2);
    }  else if (value3 == 1) {
        r8u_call_00199d60(ptr2, value2);
        if (GT_LOAD_P(void, ptr2[0]) == 0) {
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
        tmp4 = r8u_vcfn_0019b4c8_1(GT_LOAD_P(void, tmp->f_3c), ptr);
        *(u32 *)(void *)((u8 *)GT_LOAD_P(void, ptr2[0]) + 0x13c) =(*(u32 *)(void *)((u8 *)GT_LOAD_P(void, ptr2[0]) + 0x13c) & 0xfffffff7)| (u32)(tmp4 != 0) << 3;
        r8u_call_002579ec(ptr2);
    }
    return;
}