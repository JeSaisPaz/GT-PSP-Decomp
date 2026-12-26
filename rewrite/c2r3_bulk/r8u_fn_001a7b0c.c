/* GT PSP EBOOT 0x001a7b0c - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void r8u_call_001a1cf0(void * p0);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257b7c(void * p0);
extern void r8u_call_00265b3c(void * p0, u32 p1);
extern void r8u_call_00265d68(void * p0);
extern u32 r8u_call_00277fd0(u32 p0, void * p1, void * p2);
extern u8 r8u_data_004a10d4[];

u32 r8u_fn_001a7b0c(R8uV001a7b0c_0 * value, u32 value2)
{
    s32 tmp = 0;
    u32 tmp2 = 0;
    u8 ptr[4];
    u32 ptr2[3];

    tmp2 = 0;
    if (value->f_b8 != 0) {
        r8u_call_001a1cf0(ptr2);
        tmp = value->f_b8;
        if (tmp == 0) {
            r8u_call_00257b7c(r8u_data_004a10d4);
        }
        r8u_call_00265b3c(ptr,value2);
        r8u_call_00277fd0(tmp,ptr2,ptr);
        r8u_call_00265d68(ptr);
        r8u_call_002579ec(ptr2);
        tmp2 = ptr2[0];
    }
    return tmp2;
}