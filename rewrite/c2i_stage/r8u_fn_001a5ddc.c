/* GT PSP EBOOT 0x001a5ddc - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_call_003f5054(void * p0, void *, void *);

void r8u_fn_001a5ddc(R8uV001a5ddc_0 * value, s32 value2)
{
    int tmp = 0;
    int tmp2 = 0;
    void * tmp3 = 0;
    R8uV001a5ddc_1 * ptr = 0;
    u32 tmp4 = 0;
    void * tmp5 = 0;
    s32 tmp6 = 0;

    tmp3 = GT_LOAD_P(void, value->f_12c);
    tmp5 = GT_LOAD_P(void, value->f_130);
    tmp = tmp3 != tmp5;
    tmp4 = 0;
    while( 1 ) {
        tmp6 = tmp4 * 4;
        tmp2 = (u32)(((u8 *)(tmp5) - (u8 *)(tmp3)) >> 2) <= tmp4;
        ptr = (void *)((void *)(((u8 *)tmp3)+ tmp6));
        tmp4 = tmp4 + 1;
        if (tmp2) break;
        if (ptr->f_0 == value2) {
            ptr->f_0 = 0;
            tmp5 = GT_LOAD_P(void, value->f_130);
            tmp3 = GT_LOAD_P(void, value->f_12c);
        }
        if (*(s32 *)(void *)((u8 *)(tmp3) + ((tmp6))) != 0) {
            tmp = 0;
        }
    }
    if (tmp) {
        r8u_call_003f5054((void *)((void *)(((u8 *)value)+ 300)), GT_LOAD_P(void, value->f_12c), GT_LOAD_P(void, value->f_130));
        return;
    }
    return;
}