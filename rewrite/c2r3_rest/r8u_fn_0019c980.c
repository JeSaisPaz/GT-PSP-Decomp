/* GT PSP EBOOT 0x0019c980 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void * r8u_call_0020b8c8(void * p0);
extern void r8u_call_0020bec8(void *, s32);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00259438(void * p0);
extern void r8u_call_00271a88(void * p0);
extern void r8u_call_00272724(void * p0, void * p1);
extern u32 r8u_call_00279a34(void * p0, u32 p1, void * p2, void * p3);

void r8u_fn_0019c980(R8uV0019c980_1 * value, u32 value2)
{
    R8uV0019c980_x * ptr = 0;
    u32 tmp = 0;
    u8 ptr2[4];
    R8uV0019c980_x * ptr3 = 0;
    u8 ptr4[24];

    r8u_call_0020bec8(value, value2);
    r8u_call_00259438(&ptr3);
    ptr = (void *)r8u_call_0020b8c8(value);
    tmp = r8u_vcfn_0019c980_1(GT_LOAD_P(void, GT_LOAD_P(R8uV0019c980_0, ptr->f_0)->f_24), ptr);
    r8u_call_00272724(ptr4,(void *)(((u8 *)value)+ 0x78));
    r8u_call_00279a34(ptr2,tmp,&ptr3,ptr4);
    r8u_call_002579ec(ptr2);
    r8u_call_00271a88(ptr4);
    if (ptr3 != 0) {
        tmp = r8u_vcfn_0019c980_2(GT_LOAD_P(void, GT_LOAD_P(R8uV0019c980_0, ptr3->f_0)->f_24), ptr3);
        value->f_b4 = tmp;
    }
    r8u_call_002579ec(&ptr3);
    return;
}