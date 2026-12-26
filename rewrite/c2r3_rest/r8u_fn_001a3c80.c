/* GT PSP EBOOT 0x001a3c80 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_call_001a2ea4(void * p0);
extern u32 r8u_call_001a2f38(void * p0);
extern void r8u_call_001a2f84(void * p0, u32 p1);
extern u32 r8u_call_001a317c(void * p0);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ab8(void * p0, void * p1);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_00257b7c(void * p0);
extern void r8u_call_00272aa0(void * p0);
extern void r8u_call_00316844(void);
extern u32 r8u_call_003559e0(u32 p0);
extern u32 r8u_scalar_00000000;
extern u8 r8u_data_004a0f34[];

void r8u_fn_001a3c80(R8uV001a3c80_1 * value, u32 value2)
{
    int tmp = 0;
    R8uV001a3c80_0 * tmp2 = 0;
    u32 * ptr = 0;
    R8uV001a3c80_2 * ptr2 = 0;
    u32 * ptr3 = 0;
    void * tmp3 = 0;
    u32 tmp4 = 0;
    u32 tmp5 = 0;
    u32 tmp6 = 0;
    u8 ptr4[4];
    u32 tmp7 = 0;
    u32 tmp8 = 0;
    void * tmp9 = 0;
    s32 tmp10 = 0;

    tmp10 = r8u_call_001a317c(value);
    if (tmp10 != 0) {
        while (tmp10 = r8u_call_001a2ea4(value), tmp10 == 0) {
            r8u_call_00316844();
            r8u_call_003559e0(1);
        }
        tmp10 = r8u_call_001a2ea4(value);
        if ((tmp10 == 1) && (tmp10 = r8u_call_001a2f38(value), tmp10 == 0)) {
            if (GT_LOAD_P(R8uV001a3c80_2, value->f_2c) != 0) {
                r8u_call_00272aa0(ptr4);
                ptr3 = &tmp7;
                do {
                    ptr = (void *)(((u32 *)ptr3)+ 1);
                    r8u_call_00272aa0(ptr3);
                    ptr3 = ptr;
                }  while ((void *)&tmp9 != ptr);
                tmp5 = value2;
                r8u_call_00257ab8(&tmp6,&tmp5);
                if ((void *)&tmp7 != (void *)&tmp6) {
                    r8u_call_00257ad8(&tmp7,tmp6);
                }
                r8u_call_002579ec(&tmp6);
                tmp3 = value;
                r8u_call_00257ab8(&tmp4,&tmp3);
                if ((void *)&tmp8 != (void *)&tmp4) {
                    r8u_call_00257ad8(&tmp8,tmp4);
                }
                r8u_call_002579ec(&tmp4);
                ptr2 = GT_LOAD_P(R8uV001a3c80_2, value->f_2c);
                if (ptr2 == 0) {
                    r8u_call_00257b7c(r8u_data_004a0f34);
                    tmp10 = r8u_scalar_00000000;
                }  else {
                    tmp2 = GT_LOAD_P(R8uV001a3c80_0, ptr2->f_0);
                }
                r8u_vcfn_001a3c80_1(GT_LOAD_P(void, tmp2->f_cc), ptr2, ptr4, 2, &tmp7);
                ptr3 = &tmp8;
                do {
                    r8u_call_002579ec(ptr3);
                    tmp = ptr3 != (void *)&tmp7;
                    ptr3 = (void *)(((u32 *)ptr3)+ -1);
                }  while (tmp);
                r8u_call_002579ec(ptr4);
            }
            r8u_call_001a2f84(value,1);
        }
    }
    return;
}