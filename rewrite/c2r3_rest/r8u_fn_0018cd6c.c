/* GT PSP EBOOT 0x0018cd6c - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_0016635c(void * p0, u32 p1, u32 p2, u32 p3, void * p4);
extern void r8u_call_0017f440(void * p0);
extern void r8u_call_0017ff74(void * p0, u32 p1);
extern void r8u_call_001899e8(void * p0, void * p1, u32 p2, u32 p3);
extern void r8u_call_00189c1c(float p0, void * p1);
extern void r8u_call_00189db8(void * p0);
extern u32 r8u_call_0018ca1c(void * p0);
extern void r8u_call_001a4eb0(u32 p0);
extern void r8u_call_001a94b8(u32 p0);
extern GT_PTR32(R8uV0018cd6c_1) r8u_scalar_004f28e8;

void r8u_fn_0018cd6c(R8uV0018cd6c_0 * value, u32 value2)
{
    s32 tmp = 0;
    s32 tmp2 = 0;
    float ptr[4];

    tmp2 = 0;
    tmp = r8u_call_0018ca1c(value);
    r8u_call_001a94b8(value2);
    r8u_call_0017ff74((void *)(((u8 *)value)+ 0x130),value2);
    ptr[0] = value->f_220;
    if (ptr[0] != value->f_224) {
        do {
            tmp2 = tmp2 + *(s8 *)(void *)((u8 *)(value) + (((s32)gt_fpu_bits(ptr[0])) + (0x428)));
            r8u_call_001899e8(value,ptr,0x80,1);
        }  while (ptr[0] != value->f_224);
    }
    value->f_4a8 = tmp2;
    r8u_call_0016635c(value,0,0,0,ptr);
    value->f_4ac = (s32)(ptr[0] / ((GT_LOAD_P(R8uV0018cd6c_1, r8u_scalar_004f28e8)->f_68 + 14.0f) * GT_LOAD_P(R8uV0018cd6c_1, r8u_scalar_004f28e8)->f_24));
    r8u_call_0016635c(value,0,0,0,ptr);
    value->f_4b0 = ptr[0] - (float)value->f_4ac * ((GT_LOAD_P(R8uV0018cd6c_1, r8u_scalar_004f28e8)->f_68 + 14.0f) * GT_LOAD_P(R8uV0018cd6c_1, r8u_scalar_004f28e8)->f_24);
    if (value->f_4b4 == 0) {
        r8u_call_00189db8(value);
    }  else if (value->f_4b4 == 1) {
        value->f_4b8 = value->f_4b8 + (float)tmp;
        if (value->f_4c0 != '\0') {
            value->f_4bc = tmp + value->f_4bc;
        }
        r8u_call_0016635c(value,0,0,0,ptr);
        r8u_call_00189c1c(ptr[0],value);
    }
    r8u_call_0017f440((void *)(((u8 *)value)+ 0x130));
    r8u_call_001a4eb0(value2);
    return;
}