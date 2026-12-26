/* GT PSP EBOOT 0x001a7f68 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern u32 r8u_call_001a3120(u32 p0);
extern u32 r8u_call_001a317c(u32 p0);
extern u32 r8u_call_001a6658(void * p0, u32 p1);
extern void r8u_call_001a7dcc(u32 p0, void * p1);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ab8(void * p0, void * p1);
extern void r8u_call_00257b7c(void * p0);
extern u8 r8u_data_004a10ac[];
extern u8 r8u_data_004f2ed8[];

void r8u_fn_001a7f68(u32 value)
{
    s32 tmp = 0;
    u8 ptr[4];
    s32 ptr2[3];

    r8u_call_001a6658(ptr2,value);
    tmp = ptr2[0];
    if (ptr2[0] == 0) {
        r8u_call_00257b7c(r8u_data_004a10ac);
    }
    tmp = r8u_call_001a317c(tmp);
    if (tmp != 0) {
        if (ptr2[0] == 0) {
            r8u_call_00257b7c(r8u_data_004a10ac);
        }
        tmp = r8u_call_001a3120(ptr2[0]);
        if (tmp == 0) {
            r8u_call_00257ab8(ptr,r8u_data_004f2ed8);
            r8u_call_001a7dcc(value,ptr);
            r8u_call_002579ec(ptr);
        }
    }
    r8u_call_002579ec(ptr2);
    return;
}