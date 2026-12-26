/* GT PSP EBOOT 0x00185264 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_0016a9f4(void * p0, void * p1);
extern u32 r8u_call_0018049c(void * p0, void * p1);
extern void r8u_call_00257b7c(void * p0);
extern u8 r8u_data_0049f9b4[];

void r8u_fn_00185264(R8uV00185264_0 * value, R8uV00185264_1 * value2)
{
    u32 tmp = 0;
    R8uV00185264_x * ptr = 0;

    r8u_call_0016a9f4(value, value2);
    if (value2 != 0) {
        r8u_call_0018049c((void *)(((u8 *)value)+ 0xf0),(void *)(((u8 *)value2)+ 0xf0));
        ptr = GT_LOAD_P(void, value->f_1e0);
        if (ptr == 0) {
            r8u_call_00257b7c(r8u_data_0049f9b4);
        }
        r8u_vcfn_00185264_1(GT_LOAD_P(void, GT_LOAD_P(R8uV00185264_2, ptr->f_0)->f_18), ptr, value2->f_1e0);
        tmp = value2->f_1e4;
        value->f_1e9 = value2->f_1e9;
        value->f_1e4 = tmp;
    }
    return;
}