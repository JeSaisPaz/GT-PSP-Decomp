/* GT PSP EBOOT 0x001abe84 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void * r8u_call_001a55d0(u32 p0);
extern void * r8u_call_001a6c8c(void * p0);
extern u32 r8u_call_001b94dc(u32 p0);
extern void r8u_call_00257930(void * p0);
extern void r8u_call_00257a08(void * p0);

void r8u_fn_001abe84(R8uV001abe84_1 * value, s32 value2)
{
    void * tmp = 0;
    void * tmp2 = 0;
    s32 tmp3 = 0;

    if (value2 != 0) {
        if (GT_LOAD_P(R8uV001abe84_2, value->f_40) == 0) {
            tmp2 = GT_LOAD_P(void, value->f_50);
            goto label_001abec0;
        }
        if (GT_LOAD_P(R8uV001abe84_2, value->f_40)->f_4 != 0) {
            tmp3 = r8u_call_001b94dc(value2);
            tmp = r8u_call_001a6c8c(value);
            if (tmp3 != tmp) {
                return;
            }
            tmp2 = r8u_call_001a55d0(value2);
            if (tmp2 != 0) {
                r8u_call_00257a08(tmp2);
            }
            if (GT_LOAD_P(void, value->f_50) == 0) {
                GT_STORE_P(value->f_50 , tmp2);
                return;
            }
            r8u_call_00257930(GT_LOAD_P(void, value->f_50));
            GT_STORE_P(value->f_50 , tmp2);
            return;
        }
    }
    tmp2 = GT_LOAD_P(void, value->f_50);
    label_001abec0: if (tmp2 == 0) {
        GT_STORE_P(value->f_50 , 0);
    }  else {
        r8u_call_00257930(GT_LOAD_P(void, value->f_50));
        GT_STORE_P(value->f_50 , 0);
    }
    return;
}