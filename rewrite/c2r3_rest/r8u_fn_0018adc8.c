/* GT PSP EBOOT 0x0018adc8 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_0018a170(void * p0, u32 p1);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_00257b7c(void * p0);
extern void r8u_call_00281b1c(void * p0, u32 p1);
extern u32 r8u_scalar_00000000;
extern u8 r8u_scalar_00000168;
extern u32 r8u_scalar_0000016c;
extern u8 r8u_data_0049fc7c[];
extern u8 r8u_data_0049fcb8[];

void r8u_fn_0018adc8(u32 * self, u32 value2, s32 value3, R8uV0018adc8_1 * fourth)
{
    s8 tmp = 0;
    R8uV0018adc8_0 * tmp2 = 0;
    u32 tmp3 = 0;
    R8uV0018adc8_1 * ptr = 0;
    u32 tmp4 = 0;
    u32 tmp5 = 0;
    GT_PTR32(void) ptr2[2];
    s32 tmp6 = 0;

    if (value3 == 0) {
        r8u_call_0018a170(ptr2, value2);
        if (GT_LOAD_P(void, ptr2[0]) == 0) {
            r8u_call_00257b7c(r8u_data_0049fcb8);
            tmp = '\0';
        }  else {
            tmp = *(s8 *)(void *)((u8 *)GT_LOAD_P(void, ptr2[0]) + 0x168);
        }
        if (tmp == '\0') {
            r8u_call_00281b1c(&tmp4,0xffffffff);
            if (self != (void *)&tmp4) {
                r8u_call_00257ad8(self,tmp4);
            }
            r8u_call_002579ec(&tmp4);
        }  else {
            if (GT_LOAD_P(void, ptr2[0]) == 0) {
                r8u_call_00257b7c(r8u_data_0049fcb8);
                tmp3 = 0x8e060000;
            }  else {
                tmp3 = *(u32 *)(void *)((u8 *)GT_LOAD_P(void, ptr2[0]) + 0x16c);
            }
            r8u_call_00281b1c(&tmp5,tmp3);
            if (self != (void *)&tmp5) {
                r8u_call_00257ad8(self,tmp5);
            }
            r8u_call_002579ec(&tmp5);
        }
    }  else {
        if (value3 != 1) {
            return;
        }
        r8u_call_0018a170(ptr2, value2);
        ptr = (void *)GT_LOAD_P(void, fourth->f_0);
        if (ptr == 0) {
            r8u_call_00257b7c(r8u_data_0049fc7c);
            tmp6 = r8u_scalar_00000000;
        }  else {
            tmp2 = GT_LOAD_P(void, ptr->f_0);
        }
        tmp6 = r8u_vcfn_0018adc8_1(GT_LOAD_P(void, tmp2->f_3c), ptr);
        if (tmp6 < 0) {
            if (GT_LOAD_P(void, ptr2[0]) == 0) {
                r8u_call_00257b7c(r8u_data_0049fcb8);
                r8u_scalar_00000168 = 0;
            }  else {
                *(u8 *)(void *)((u8 *)GT_LOAD_P(void, ptr2[0]) + 0x168) = 0;
            }
        }  else {
            if (GT_LOAD_P(void, ptr2[0]) == 0) {
                r8u_call_00257b7c(r8u_data_0049fcb8);
                r8u_scalar_00000168 = 1;
            }  else {
                *(u8 *)(void *)((u8 *)GT_LOAD_P(void, ptr2[0]) + 0x168) = 1;
            }
            if (GT_LOAD_P(void, ptr2[0]) == 0) {
                r8u_call_00257b7c(r8u_data_0049fcb8);
                r8u_scalar_0000016c = tmp6;
            }  else {
                *(s32 *)(void *)((u8 *)GT_LOAD_P(void, ptr2[0]) + 0x16c) = tmp6;
            }
        }
    }
    r8u_call_002579ec(ptr2);
    return;
}