/* GT PSP EBOOT 0x0046adbc - translated from EBOOT decompilation */
#include "r8u_t13.h"

extern u64 r8u_call_0046a08c(u32 p0, void * p1, void * p2, void *, void *, void *);

u64 r8u_fn_0046adbc(u32 value, R8uV0046adbc_0 * other, R8uV0046adbc_1 * third, void *object4, void *object5, void *object6)
{
    u32 second[2] = { 0 };
    u32 first[2] = { 0 };


    second[0] = third->f_0;
    first[1] = other->f_4;
    first[0] = other->f_0;
    second[1] = third->f_4;
    return (u32) r8u_call_0046a08c(value, first, second, object4, object5, object6);
}