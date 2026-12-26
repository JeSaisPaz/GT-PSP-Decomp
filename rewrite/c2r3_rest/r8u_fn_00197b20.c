/* GT PSP EBOOT 0x00197b20 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_0016fcc4(void * p0);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ab8(void * p0, void * p1);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void * r8u_call_00381798(void * p0, u32 p1, u32 p2);
extern u8 r8u_data_004f2ed8[];

void r8u_fn_00197b20(R8uV00197b20_0 * value)
{
    u32 tmp = 0;
    u32 ptr[3];

    r8u_call_0016fcc4(value);
    r8u_call_00257ab8(ptr,r8u_data_004f2ed8);
    if ((void *)((void *)(((u8 *)value)+ 0x3c)) != (void *)ptr) {
        r8u_call_00257ad8((void *)((void *)(((u8 *)value)+ 0x3c)),ptr[0]);
    }
    r8u_call_002579ec(ptr);
    r8u_call_00381798((void *)(((u8 *)value)+ 0x2c),value->f_2c,value->f_30);
    r8u_call_00257ab8(&tmp,r8u_data_004f2ed8);
    if ((void *)((void *)(((u8 *)value)+ 0x38)) != (void *)&tmp) {
        r8u_call_00257ad8((void *)((void *)(((u8 *)value)+ 0x38)),tmp);
    }
    r8u_call_002579ec(&tmp);
    return;
}