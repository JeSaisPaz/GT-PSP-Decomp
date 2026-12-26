/* GT PSP EBOOT 0x001a9b38 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001a7370(void * p0, u32 p1);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_00257b7c(void * p0);
extern void r8u_call_00281b1c(void * p0, u32 p1);
extern u8 r8u_data_004a10bc[];
extern u8 r8u_data_004a10c4[];
extern GT_PTR32(void) r8u_scalar_00000014;

void r8u_fn_001a9b38(void * self, u32 value2, s32 value3, R8uV001a9b38_1 * fourth)
{
    s32 tmp = 0;
    R8uV001a9b38_1 * ptr = 0;
    R8uV001a9b38_0 * tmp2 = 0;
    u32 tmp3 = 0;
    GT_PTR32(void) ptr2[3];

    if (value3 == 0) {
        r8u_call_001a7370(ptr2, value2);
        if (GT_LOAD_P(void, ptr2[0]) == 0) {
            r8u_call_00257b7c(r8u_data_004a10c4);
            tmp2 = GT_LOAD_P(void, r8u_scalar_00000014);
        }  else {
            tmp2 = r8u_word_ptr(*(s32 *)(void *)((u8 *)GT_LOAD_P(void, ptr2[0]) + 0x14));
        }
        r8u_call_00281b1c(&tmp3,(*(u8 *) (void *) &tmp2->f_200) != '\0');
        if ((void *)self != (void *)&tmp3) {
            r8u_call_00257ad8(self,tmp3);
        }
        r8u_call_002579ec(&tmp3);
        r8u_call_002579ec(ptr2);
    }  else if (0 < value3) {
        r8u_call_001a7370(ptr2, value2);
        if (GT_LOAD_P(void, ptr2[0]) == 0) {
            r8u_call_00257b7c(r8u_data_004a10c4);
            ptr = (void *)GT_LOAD_P(R8uV001a9b38_2, fourth->f_0);
        }  else {
            ptr = (void *)GT_LOAD_P(R8uV001a9b38_2, fourth->f_0);
        }
        tmp2 = r8u_word_ptr(*(s32 *)(void *)((u8 *)GT_LOAD_P(void, ptr2[0]) + 0x14));
        if (ptr == 0) {
            r8u_call_00257b7c(r8u_data_004a10bc);
        }
        tmp = r8u_vcfn_001a9b38_1(GT_LOAD_P(void, GT_LOAD_P(R8uV001a9b38_2, ptr->f_0)->f_3c), ptr);
        (*(u8 *) (void *) &tmp2->f_200) = tmp != 0;
        r8u_call_002579ec(ptr2);
    }
    return;
}