/* GT PSP EBOOT 0x001a96fc - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_003f6a94(void * p0, void * p1, void * p2);

void r8u_fn_001a96fc(R8uV001a96fc_0 * value, u32 value2)
{
    R8uV001a96fc_1 * ptr = 0;
    void * tmp = 0;
    u32 ptr2[4];

    ptr = GT_LOAD_P(R8uV001a96fc_1, value->f_130);
    if (ptr == GT_LOAD_P(void, value->f_134)) {
        ptr2[0] = value2;
        r8u_call_003f6a94((void *)(((u8 *)value)+ 300),ptr,ptr2);
    }  else {
        if (ptr == 0) {
            tmp = 0;
        }  else {
            ptr->f_0 = value2;
            tmp = GT_LOAD_P(R8uV001a96fc_1, value->f_130);
        }
        GT_STORE_P(value->f_130 , (void *)(((u8 *)tmp)+ 4));
    }
    return;
}