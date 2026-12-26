/* GT PSP EBOOT 0x001a31c8 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void * r8u_call_001a317c(void * p0);
extern void r8u_call_00257b7c(void * p0);
extern void r8u_call_00265b3c(void * p0, void * p1);
extern void r8u_call_00265d68(void * p0);
extern u32 r8u_call_00277fd0(void * p0, void * p1, void * p2);
extern void r8u_call_003304e0(void * p0);
extern void r8u_call_0033057c(void * p0);
extern u8 r8u_data_004a0f9c[];
extern u8 r8u_data_004a0fa4[];
extern u8 r8u_data_004a0fac[];
extern u8 r8u_data_004a0fb4[];
extern u8 r8u_data_004a0fc4[];
extern u8 r8u_data_004a0fd4[];
extern u8 r8u_data_004a0fe4[];
extern u8 r8u_data_004f0994[];

void r8u_fn_001a31c8(R8uV001a31c8_0 * value, u32 value2)
{
    R8uV001a31c8_x * ptr = 0;
    R8uV001a31c8_x * ptr2 = 0;
    u8 ptr3[4];
    u8 ptr4[4];
    u8 ptr5[4];
    u8 ptr6[4];
    u8 ptr7[4];
    u8 ptr8[12];

    ptr = (void *)r8u_call_001a317c(value);
    if (ptr != 0) {
        r8u_vcfn_001a31c8_1(GT_LOAD_P(void, GT_LOAD_P(R8uV001a31c8_2, ptr->f_0)->f_160), ptr, value2);
        r8u_call_003304e0(r8u_data_004f0994);
        r8u_call_00265b3c(ptr8,r8u_data_004a0f9c);
        r8u_call_00277fd0(ptr,(void *)(((u8 *)value)+ 0x20),ptr8);
        r8u_call_00265d68(ptr8);
        ptr2 = GT_LOAD_P(void, value->f_20);
        if (ptr2 != 0) {
            r8u_vcfn_001a31c8_2(GT_LOAD_P(void, GT_LOAD_P(R8uV001a31c8_2, ptr2->f_0)->f_1b8), ptr2);
        }
        r8u_call_00265b3c(ptr7,r8u_data_004a0fac);
        r8u_call_00277fd0(ptr,(void *)(((u8 *)value)+ 0x24),ptr7);
        r8u_call_00265d68(ptr7);
        if (value->f_24 != 0) {
            ptr2 = GT_LOAD_P(void, value->f_20);
            if (ptr2 == 0) {
                r8u_call_00257b7c(r8u_data_004a0fa4);
            }
            r8u_vcfn_001a31c8_3(GT_LOAD_P(void, GT_LOAD_P(R8uV001a31c8_2, ptr2->f_0)->f_1b8), ptr2);
        }
        r8u_call_00265b3c(ptr6,r8u_data_004a0fb4);
        r8u_call_00277fd0(ptr,(void *)(((u8 *)value)+ 0x28),ptr6);
        r8u_call_00265d68(ptr6);
        r8u_call_00265b3c(ptr5,r8u_data_004a0fc4);
        r8u_call_00277fd0(ptr,(void *)(((u8 *)value)+ 0x2c),ptr5);
        r8u_call_00265d68(ptr5);
        r8u_call_00265b3c(ptr4,r8u_data_004a0fd4);
        r8u_call_00277fd0(ptr,(void *)(((u8 *)value)+ 0x30),ptr4);
        r8u_call_00265d68(ptr4);
        r8u_call_00265b3c(ptr3,r8u_data_004a0fe4);
        r8u_call_00277fd0(ptr,(void *)(((u8 *)value)+ 0x34),ptr3);
        r8u_call_00265d68(ptr3);
        r8u_call_0033057c(r8u_data_004f0994);
    }
    return;
}