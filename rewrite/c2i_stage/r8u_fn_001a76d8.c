/* GT PSP EBOOT 0x001a76d8 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001a2a7c(void * p0);
extern u32 r8u_call_001a3120(u32 p0);
extern u32 r8u_call_001a317c(u32 p0);
extern u32 r8u_call_001a6658(void * p0, void * p1);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257a78(u32 p0, void * p1);
extern void r8u_call_00257b7c(void * p0);
extern u8 r8u_data_004a10ac[];

u32 r8u_fn_001a76d8(u32 value, u8 * other)
{
    s32 tmp = 0;
    s32 ptr[4];

    r8u_call_001a6658(ptr, other);
    tmp = ptr[0];
    if (ptr[0] == 0) {
        r8u_call_00257b7c(r8u_data_004a10ac);
    }
    tmp = r8u_call_001a317c(tmp);
    if (tmp != 0) {
        if (ptr[0] == 0) {
            r8u_call_00257b7c(r8u_data_004a10ac);
        }
        tmp = r8u_call_001a3120(ptr[0]);
        if (tmp != 0) {
            r8u_call_00257a78(value,ptr);
            goto label_001a775c;
        }
    }
    r8u_call_001a2a7c(gt_ptr_from_u32(value));
    label_001a775c: r8u_call_002579ec(ptr);
    return value;
}