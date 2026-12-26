/* GT PSP EBOOT 0x0046a03c - translated from EBOOT decompilation */
#include "r8u_t13.h"

extern u64 r8u_call_004692a8(u32 p0, void * p1, void * p2, void *, void *, void *);

u64 r8u_fn_0046a03c(u32 value, R8uV0046a03c_0 * other, R8uV0046a03c_1 * third, void *object4, void *object5, void *object6)
{
    u32 second[2] = { 0 };
    u32 first[2] = { 0 };


    second[0] = third->f_0;
    first[1] = other->f_4;
    first[0] = other->f_0;
    second[1] = third->f_4;
    return (u32) r8u_call_004692a8(value, first, second, object4, object5, object6);
}