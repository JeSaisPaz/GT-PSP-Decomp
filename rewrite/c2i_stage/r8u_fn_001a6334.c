/* GT PSP EBOOT 0x001a6334 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001a5e58(float p0, void * p1, void * p2, void * p3);
extern void r8u_call_001e0bc4(u32 p0, void * p1, u32 p2);
extern void r8u_call_00346c54(void * p0, u32 p1, u32 p2);

void r8u_fn_001a6334(float value, R8uV001a6334_1 * other, s32 value3, s32 value4, u32 value5, R8uV001a6334_3 * arg_ptr_5)
{
    int tmp = 0;
    R8uV001a6334_0 * tmp2 = 0;
    s32 tmp3 = 0;
    u8 * ptr = 0;
    s32 tmp4 = 0;
    u8 ptr2[16];
    u8 ptr3[32];
    u8 * ptr4 = 0;
    u32 tmp5 = 0;
    s32 tmp6 = 0;

    tmp6 = 2;
    do {
        tmp = tmp6 != -1;
        tmp6 = tmp6 + -1;
    }  while (tmp);
    ptr4 = 0;
    tmp5 = value5;
    if (arg_ptr_5->f_0 != 0) {
        r8u_call_001e0bc4(arg_ptr_5->f_0,ptr3,0);
        other->f_118 = 1;
        other->f_11c = arg_ptr_5->f_0;
        ptr4 = ptr3;
    }
    r8u_vcfn_001a6334_1(GT_LOAD_P(void, GT_LOAD_P(R8uV001a6334_2, other->f_0)->f_150), other);
    if (value4 + -1 < 1) {
        tmp2 = (R8uV001a6334_0 *)GT_LOAD_P(R8uV001a6334_2, other->f_0);
    }  else {
        tmp6 = 0;
        do {
            tmp3 = 0;
            do {
                tmp = tmp3 != -1;
                tmp3 = tmp3 + -1;
            }  while (tmp);
            tmp4 = 0;
            tmp3 = value3;
            ptr = ptr2;
            do {
                tmp4 = tmp4 + 1;
                r8u_call_00346c54(ptr,tmp3,tmp5);
                ptr = (void *)(((u8 *)ptr)+ 8);
                tmp3 = tmp3 + 8;
            }  while (tmp4 != 2);
            tmp6 = tmp6 + 2;
            r8u_call_001a5e58(value,other,ptr2,ptr4);
            value3 = value3 + 0x10;
        }  while (tmp6 < value4 + -1);
        tmp2 = (R8uV001a6334_0 *)GT_LOAD_P(R8uV001a6334_2, other->f_0);
    }
    r8u_vcfn_001a6334_2(GT_LOAD_P(void, tmp2->f_154), other);
    return;
}