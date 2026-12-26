/* GT PSP EBOOT 0x00190c00 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ab8(void * p0, void * p1);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_003304e0(void * p0);
extern void r8u_call_0033057c(void * p0);
extern u8 r8u_data_004f0470[];

void r8u_fn_00190c00(void * value, u32 value2)
{
    u32 tmp = 0;
    u32 ptr[3];

    r8u_call_003304e0(r8u_data_004f0470);
    tmp = value2;
    r8u_call_00257ab8(ptr,&tmp);
    if ((void *)((void *)(((u8 *)value)+ 0x118)) != (void *)ptr) {
        r8u_call_00257ad8((void *)((void *)(((u8 *)value)+ 0x118)),ptr[0]);
    }
    r8u_call_002579ec(ptr);
    r8u_call_0033057c(r8u_data_004f0470);
    return;
}