/* GT PSP EBOOT 0x0044b62c - translated from EBOOT decompilation */
#include "r8u_t10.h"

extern void r8u_call_0044b48c(void * p0, void * p1, void * p2);

void r8u_fn_0044b62c(R8uV0044b62c_0 * value, R8uV0044b62c_1 * other, R8uV0044b62c_2 * value3)
{
    R8uV0044b62c_3 * ptr;
    void * tmp;
    u32 pair[2] = { 0 };


    other->f_0 = 0;
    pair[0] = value->f_8;
    ptr = GT_LOAD_P(void, value3->f_4);
    if (ptr == GT_LOAD_P(void, value3->f_8)) {
        pair[1] = pair[0];
        r8u_call_0044b48c(value3,ptr,pair);
    }  else {
        if (ptr == 0) {
            tmp = 0;
        }  else {
            ptr->f_4 = pair[0];
            ptr->f_0 = pair[0];
            tmp = GT_LOAD_P(void, value3->f_4);
        }
        GT_STORE_P(value3->f_4 , (void *)(((u8 *)tmp)+ 8));
    }
    return;
}