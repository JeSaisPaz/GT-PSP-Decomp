/* GT PSP EBOOT 0x00187db4 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001856cc(void * p0, u32 p1);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_00257b7c(void * p0);
extern void r8u_call_00281b1c(void * p0, u32 p1);
extern u32 r8u_scalar_00000000;
extern u8 r8u_scalar_00000128;
extern u32 r8u_scalar_0000012c;
extern u8 r8u_data_0049f9e8[];
extern u8 r8u_data_0049f9f0[];

void r8u_fn_00187db4(u32 * self, u32 value2, s32 value3, R8uV00187db4_1 * fourth)
{
    s8 tmp = 0;
    R8uV00187db4_0 * tmp2 = 0;
    u32 tmp3 = 0;
    R8uV00187db4_1 * ptr = 0;
    u32 tmp4 = 0;
    u32 tmp5 = 0;
    GT_PTR32(void) ptr2[2];
    s32 tmp6 = 0;

    if (value3 == 0) {
        r8u_call_001856cc(ptr2, value2);
        if (GT_LOAD_P(void, ptr2[0]) == 0) {
            r8u_call_00257b7c(r8u_data_0049f9f0);
            tmp = '\x04';
        }  else {
            tmp = *(s8 *)(void *)((u8 *)GT_LOAD_P(void, ptr2[0]) + 0x128);
        }
        if (tmp == '\0') {
            r8u_call_00281b1c(&tmp4,0xffffffff);
            if (self != (void *)&tmp4) {
                r8u_call_00257ad8(self,tmp4);
            }
            r8u_call_002579ec(&tmp4);
        }  else {
            if (GT_LOAD_P(void, ptr2[0]) == 0) {
                r8u_call_00257b7c(r8u_data_0049f9f0);
                tmp3 = 0xafb00000;
            }  else {
                tmp3 = *(u32 *)(void *)((u8 *)GT_LOAD_P(void, ptr2[0]) + 0x12c);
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
        r8u_call_001856cc(ptr2, value2);
        ptr = (void *)GT_LOAD_P(void, fourth->f_0);
        if (ptr == 0) {
            r8u_call_00257b7c(r8u_data_0049f9e8);
            tmp6 = r8u_scalar_00000000;
        }  else {
            tmp2 = GT_LOAD_P(void, ptr->f_0);
        }
        tmp6 = r8u_vcfn_00187db4_1(GT_LOAD_P(void, tmp2->f_3c), ptr);
        if (tmp6 < 0) {
            if (GT_LOAD_P(void, ptr2[0]) == 0) {
                r8u_call_00257b7c(r8u_data_0049f9f0);
                r8u_scalar_00000128 = 0;
            }  else {
                *(u8 *)(void *)((u8 *)GT_LOAD_P(void, ptr2[0]) + 0x128) = 0;
            }
        }  else {
            if (GT_LOAD_P(void, ptr2[0]) == 0) {
                r8u_call_00257b7c(r8u_data_0049f9f0);
                r8u_scalar_00000128 = 1;
            }  else {
                *(u8 *)(void *)((u8 *)GT_LOAD_P(void, ptr2[0]) + 0x128) = 1;
            }
            if (GT_LOAD_P(void, ptr2[0]) == 0) {
                r8u_call_00257b7c(r8u_data_0049f9f0);
                r8u_scalar_0000012c = tmp6;
            }  else {
                *(s32 *)(void *)((u8 *)GT_LOAD_P(void, ptr2[0]) + 0x12c) = tmp6;
            }
        }
    }
    r8u_call_002579ec(ptr2);
    return;
}