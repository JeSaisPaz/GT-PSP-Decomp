/* GT PSP EBOOT 0x0018a2f4 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_0018a170(void * p0, u32 p1);
extern void r8u_call_0018a268(u32 p0, u32 p1);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257b7c(void * p0);
extern u8 r8u_data_0049fcb8[];

void r8u_fn_0018a2f4(u32 value, u32 value2, s32 value3, u32 value4)
{
    s32 ptr[4];

    (void)value;

    if (0 < value3) {
        r8u_call_0018a170(ptr, value2);
        if (ptr[0] == 0) {
            r8u_call_00257b7c(r8u_data_0049fcb8);
        }
        r8u_call_0018a268(ptr[0],value4);
        r8u_call_002579ec(ptr);
    }
    return;
}