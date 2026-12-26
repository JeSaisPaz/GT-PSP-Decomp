/* GT PSP EBOOT 0x0018591c - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001854e4(u32 p0, u32 p1);
extern void r8u_call_001856cc(void * p0, u32 p1);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257b7c(void * p0);
extern u8 r8u_data_0049f9e8[];
extern u8 r8u_data_0049f9f0[];

void r8u_fn_0018591c(u32 value, u32 value2, s32 value3, R8uV0018591c_0 * fourth)
{
    u32 tmp = 0;
    R8uV0018591c_0 * ptr = 0;
    s32 ptr2[4];

    (void)value;

    if (0 < value3) {
        r8u_call_001856cc(ptr2, value2);
        if (ptr2[0] == 0) {
            r8u_call_00257b7c(r8u_data_0049f9f0);
        }
        ptr = (void *)GT_LOAD_P(R8uV0018591c_1, fourth->f_0);
        if (ptr == 0) {
            r8u_call_00257b7c(r8u_data_0049f9e8);
        }
        tmp = r8u_vcfn_0018591c_1(GT_LOAD_P(void, GT_LOAD_P(R8uV0018591c_1, ptr->f_0)->f_3c), ptr);
        r8u_call_001854e4(ptr2[0],tmp);
        r8u_call_002579ec(ptr2);
    }
    return;
}