/* GT PSP EBOOT 0x00189db8 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001899c0(void *);
extern void r8u_call_001899e8(void * p0, void * p1, u32 p2, u32 p3);
extern u32 r8u_call_00189b58(void * p0, u32 p1);
extern void r8u_call_00249738(void * p0, float p1, float p2);
extern GT_PTR32(R8uV00189db8_1) r8u_scalar_004f28e8;

void r8u_fn_00189db8(R8uV00189db8_0 * value)
{
    void * tmp = 0;
    void * tmp2 = 0;
    s32 tmp3 = 0;
    s32 ptr[4];
    s32 tmp4 = 0;
    s32 tmp5 = 0;

    (void)tmp;
    (void)tmp2;

    r8u_call_001899c0(value);
    if (value->f_4ac < value->f_4a8) {
        ptr[0] = value->f_224 + -1;
        if (ptr[0] < 0) {
            ptr[0] = value->f_224 + 0x7f;
        }
        tmp4 = value->f_220 + -1;
        if (tmp4 < 0) {
            tmp4 = value->f_220 + 0x7f;
        }
        if (tmp4 != ptr[0]) {
            tmp5 = (s32)*(s8 *)(void *)((u8 *)(value) + ((ptr[0]) + (0x428)));
            tmp3 = ptr[0];
            if (tmp5 < value->f_4ac) {
                do {
                    r8u_call_001899e8(value,ptr,0x80,0xffffffff);
                    if (tmp4 == ptr[0]) {
                        tmp3 = 0;
                        break;
                    }
                    tmp5 = tmp5 + *(s8 *)(void *)((u8 *)(value) + ((ptr[0]) + (0x428)));
                    tmp3 = ptr[0];
                }  while (tmp5 < value->f_4ac);
            }
            if (0 < tmp5) {
                tmp4 = 0;
                r8u_call_00249738(GT_LOAD_P(void, r8u_scalar_004f28e8),0.0f,(GT_LOAD_P(R8uV00189db8_1, r8u_scalar_004f28e8)->f_68 + 14.0f) * GT_LOAD_P(R8uV00189db8_1, r8u_scalar_004f28e8)->f_24 * (float)(value->f_4ac - tmp5) + value->f_4b0);
                ptr[0] = tmp3;
                do {
                    tmp4 = tmp4 + 1;
                    r8u_call_00189b58(value,ptr[0]);
                    r8u_call_001899e8(value,ptr,0x80,1);
                }  while (tmp4 != tmp5);
            }
        }
    }  else {
        ptr[0] = value->f_220;
        if (ptr[0] != value->f_224) {
            do {
                r8u_call_00189b58(value,ptr[0]);
                r8u_call_001899e8(value,ptr,0x80,1);
            }  while (value->f_224 != ptr[0]);
        }
    }
    return;
}