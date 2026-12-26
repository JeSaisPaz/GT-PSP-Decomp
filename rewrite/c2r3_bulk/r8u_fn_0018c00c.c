/* GT PSP EBOOT 0x0018c00c - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern u32 r8u_call_0035c804(void * p0, u32 p1);
extern void r8u_call_0038142c(void * p0, void * p1);
extern void * r8u_call_003815e0(void * p0, void * p1);
extern u8 r8u_data_00570fd0[];
extern u8 r8u_data_00570fdc[];

void r8u_fn_0018c00c(R8uV0018c00c_1 * value)
{
    u32 tmp = 0;
    s32 tmp2 = 0;
    u32 * ptr = 0;
    void * tmp3 = 0;
    s32 tmp4 = 0;
    u8 ptr2[4];
    GT_PTR32(void) ptr3[3];

    tmp4 = 0;
    tmp3 = (void *)(((u8 *)value)+ 0x228);
    tmp = value->f_e0;
    value->f_220 = 0;
    value->f_e0 = tmp & 0xffffbfff;
    value->f_224 = 0;
    value->f_4a8 = 0;
    value->f_4ac = 0;
    value->f_4b0 = 0;
    value->f_4b4 = 1;
    value->f_4b8 = 0;
    value->f_4bc = 0;
    value->f_4c0 = 0;
    value->f_1f4 = 1;
    value->f_168 = 0;
    value->f_16c = 0;
    value->f_166 = 1;
    value->f_120 = 1;
    value->f_e0 = value->f_e0 | 0x40000;
    do {
        GT_STORE_P(ptr3[0], r8u_data_00570fdc);
        r8u_call_003815e0(tmp3,ptr3);
        tmp4 = tmp4 + 1;
        tmp3 = (void *)(((u8 *)tmp3)+ 4);
        ptr = (void *)(GT_LOAD_P(void, ptr3[0]) + -0xc);
        if ((ptr != (void *)r8u_data_00570fd0) && (tmp2 = r8u_call_0035c804(GT_LOAD_P(void, ptr3[0]) + -4,0xffffffff), tmp2 < 1)) {
            r8u_call_0038142c(ptr,ptr2);
        }
    }  while (tmp4 != 0x80);
    value->f_e0 =(( value->f_e0) & 0xffffbfff)|(tmp & 0x4000);
    return;
}