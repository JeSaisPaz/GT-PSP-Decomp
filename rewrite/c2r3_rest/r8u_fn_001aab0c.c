/* GT PSP EBOOT 0x001aab0c - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001a7370(void * p0, u32 p1);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257b7c(void * p0);
extern u32 r8u_call_0035c804(void * p0, u32 p1);
extern void r8u_call_0038142c(void * p0, void * p1);
extern u8 r8u_data_004a10bc[];
extern u8 r8u_data_004a10c4[];
extern u8 r8u_data_00570fd0[];

void r8u_fn_001aab0c(u32 value, u32 value2, s32 value3, R8uV001aab0c_1 * fourth)
{
    s32 tmp = 0;
    R8uV001aab0c_1 * ptr = 0;
    u8 ptr2[4];
    R8uV001aab0c_1 * ptr3 = 0;
    GT_PTR32(void) ptr4[2];

    (void)value;

    if (value3 == 1) {
        r8u_call_001a7370(&ptr3, value2);
        ptr = (void *)GT_LOAD_P(R8uV001aab0c_2, fourth->f_0);
        if (ptr == 0) {
            r8u_call_00257b7c(r8u_data_004a10bc);
        }
        r8u_vcfn_001aab0c_1(GT_LOAD_P(void, GT_LOAD_P(R8uV001aab0c_2, ptr->f_0)->f_c), ptr4, ptr);
        if (ptr3 == 0) {
            r8u_call_00257b7c(r8u_data_004a10c4);
        }
        r8u_vcfn_001aab0c_2(GT_LOAD_P(void, GT_LOAD_P(R8uV001aab0c_2, ptr3->f_0)->f_188), ptr3, GT_LOAD_P(void, ptr4[0]));
        if (((void *)(GT_LOAD_P(void, ptr4[0]) + -0xc) != (void *)r8u_data_00570fd0) && (tmp = r8u_call_0035c804(GT_LOAD_P(void, ptr4[0]) + -4,0xffffffff), tmp < 1)) {
            r8u_call_0038142c((void *)(GT_LOAD_P(void, ptr4[0]) + -0xc),ptr2);
        }
        r8u_call_002579ec(&ptr3);
    }
    return;
}