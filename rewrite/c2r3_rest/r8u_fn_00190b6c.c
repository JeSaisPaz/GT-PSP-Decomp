/* GT PSP EBOOT 0x00190b6c - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001fe244(void * p0, u32);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ab8(void * p0, void * p1);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern u8 r8u_data_004f2ed8[];

void r8u_fn_00190b6c(void * value, u32 value2)
{
    u32 tmp = 0;
    u32 ptr[3];

    r8u_call_001fe244(value, value2);
    r8u_call_00257ab8(ptr,r8u_data_004f2ed8);
    if ((void *)((void *)(((u8 *)value)+ 0x118)) != (void *)ptr) {
        r8u_call_00257ad8((void *)((void *)(((u8 *)value)+ 0x118)),ptr[0]);
    }
    r8u_call_002579ec(ptr);
    r8u_call_00257ab8(&tmp,r8u_data_004f2ed8);
    if ((void *)((void *)(((u8 *)value)+ 0x11c)) != (void *)&tmp) {
        r8u_call_00257ad8((void *)((void *)(((u8 *)value)+ 0x11c)),tmp);
    }
    r8u_call_002579ec(&tmp);
    return;
}