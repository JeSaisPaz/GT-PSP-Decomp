/* GT PSP EBOOT 0x0018a268 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_00235af0(void * p0, void * p1);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ab8(void * p0, void * p1);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern u8 r8u_data_004f2ed8[];

void r8u_fn_0018a268(void * value, R8uV0018a268_0 * other)
{
    u32 * ptr = 0;
    u32 tmp = 0;
    u32 ptr2[3];

    ptr = (void *)((void *)(((u8 *)value)+ 300));
    if (other->f_0 == 0) {
        r8u_call_00257ab8(ptr2,r8u_data_004f2ed8);
        if (ptr != (void *)ptr2) {
            r8u_call_00257ad8(ptr,ptr2[0]);
        }
        r8u_call_002579ec(ptr2);
    }  else {
        r8u_call_00235af0(&tmp, other);
        if (ptr != (void *)&tmp) {
            r8u_call_00257ad8(ptr,tmp);
        }
        r8u_call_002579ec(&tmp);
    }
    return;
}