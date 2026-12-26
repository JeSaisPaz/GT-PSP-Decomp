/* GT PSP EBOOT 0x001a1614 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_call_001a0250(void * p0, void *);
extern void r8u_call_001a14a0(void * p0, u32 p1, void * p2);
extern void r8u_call_001e0c2c(void * p0, void * p1);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257b7c(void * p0);
extern u32 r8u_scalar_00000000;
extern u8 r8u_data_004a0f08[];

void r8u_fn_001a1614(R8uV001a1614_1 * value, u32 value2, u32 value3_word, u32 value4_word, u32 value5_word)
{
    u8 value3 = (u8) value3_word;
    u8 value4 = (u8) value4_word;
    u8 value5 = (u8) value5_word;
    R8uV001a1614_0 * tmp = 0;
    GT_PTR32(int) ptr[4];
    s32 tmp2 = 0;

    if ((((((value->f_138) & 5) == 1) && (value3 == '\0')) && (value4 != '\0')) && ((value5 != '\0' && (tmp2 = r8u_call_001a0250(value, gt_ptr_from_u32(value2)), tmp2 == 0)))) {
        r8u_call_001e0c2c(ptr,value);
        if (GT_LOAD_P(s32, ptr[0]) == 0) {
            r8u_call_00257b7c(r8u_data_004a0f08);
            tmp = 0;
        }  else {
            tmp = GT_LOAD_P(R8uV001a1614_0, *(GT_PTR32(R8uV001a1614_0) *) GT_LOAD_P(s32, ptr[0]));
        }
        tmp2 = r8u_vcfn_001a1614_1(GT_LOAD_P(void, tmp->f_18), GT_LOAD_P(s32, ptr[0]), value2);
        if (tmp2 != 0) {
            r8u_call_001a14a0(value,value2,ptr);
        }
        r8u_call_002579ec(ptr);
    }
    return;
}