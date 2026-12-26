/* GT PSP EBOOT 0x0019f24c - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_00257b7c(void * p0);
extern u8 r8u_data_004a0bf4[];
extern u8 r8u_scalar_004ef8f0;

void r8u_fn_0019f24c(u32 value, s32 value2, R8uV0019f24c_0 * third)
{
    s32 tmp = 0;
    R8uV0019f24c_0 * ptr = 0;

    (void)value;

    if (value2 == 1) {
        ptr = (void *)GT_LOAD_P(R8uV0019f24c_1, third->f_0);
        if (ptr == 0) {
            r8u_call_00257b7c(r8u_data_004a0bf4);
        }
        tmp = r8u_vcfn_0019f24c_1(GT_LOAD_P(void, GT_LOAD_P(R8uV0019f24c_1, ptr->f_0)->f_3c), ptr);
        r8u_scalar_004ef8f0 = tmp != 0;
    }
    return;
}