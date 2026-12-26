/* GT PSP EBOOT 0x001a61c0 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001a5e58(float p0, void * p1, void * p2, void * p3);
extern void r8u_call_001e0bc4(u32 p0, void * p1, u32 p2);
extern void r8u_call_00346c54(void * p0, u32 p1, u32 p2);

void r8u_fn_001a61c0(float value, R8uV001a61c0_1 * other, s32 value3, s32 value4, u32 value5, R8uV001a61c0_3 * arg_ptr_5)
{
    int tmp = 0;
    R8uV001a61c0_0 * tmp2 = 0;
    s32 tmp3 = 0;
    s32 tmp4 = 0;
    u32 * ptr = 0;
    u32 tmp5 = 0;
    u32 tmp6 = 0;
    u32 tmp7 = 0;
    u32 tmp8 = 0;
    u8 ptr2[32];
    u8 * ptr3 = 0;
    s32 tmp9 = 0;

    (void)tmp6;

    tmp9 = 2;
    do {
        tmp = tmp9 != -1;
        tmp9 = tmp9 + -1;
    }  while (tmp);
    ptr3 = 0;
    if (arg_ptr_5->f_0 != 0) {
        r8u_call_001e0bc4(arg_ptr_5->f_0,ptr2,0);
        other->f_118 = 1;
        other->f_11c = arg_ptr_5->f_0;
        ptr3 = ptr2;
    }
    tmp9 = 1;
    do {
        tmp = tmp9 != 0;
        tmp9 = tmp9 + -1;
    }  while (tmp);
    r8u_vcfn_001a61c0_1(GT_LOAD_P(void, GT_LOAD_P(R8uV001a61c0_2, other->f_0)->f_150), other);
    if (value4 + -1 < 1) {
        tmp2 = (R8uV001a61c0_0 *)GT_LOAD_P(R8uV001a61c0_2, other->f_0);
    }  else {
        tmp9 = 0;
        do {
            tmp4 = 0;
            tmp3 = value3;
            ptr = &tmp5;
            do {
                if ((tmp9 == 0) || (tmp4 != 0)) {
                    r8u_call_00346c54(ptr,tmp3,value5);
                }  else {
                    tmp5 = tmp7;
                    tmp6 = tmp8;
                }
                tmp4 = tmp4 + 1;
                ptr = (void *)(((u8 *)ptr) + 8);
                tmp3 = tmp3 + 8;
            }  while (tmp4 != 2);
            tmp9 = tmp9 + 1;
            r8u_call_001a5e58(value,other,&tmp5,ptr3);
            value3 = value3 + 8;
        }  while (value4 + -1 != tmp9);
        tmp2 = (R8uV001a61c0_0 *)GT_LOAD_P(R8uV001a61c0_2, other->f_0);
    }
    r8u_vcfn_001a61c0_2(GT_LOAD_P(void, tmp2->f_154), other);
    return;
}