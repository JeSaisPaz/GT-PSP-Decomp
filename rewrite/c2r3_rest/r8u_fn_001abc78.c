/* GT PSP EBOOT 0x001abc78 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001a5314(u32 p0, void * p1);
extern void r8u_call_001a531c(u32 p0, void * p1);
extern void r8u_call_001aba10(u32 p0, u32 p1, u32 p2);
extern u32 r8u_call_001b5e60(void);
extern void r8u_call_001f982c(void * p0);
extern void r8u_call_00257970(void * p0);
extern void r8u_call_00257a28(void * p0);
extern void r8u_call_00277e84(void);
extern void r8u_call_003304e0(void * p0);
extern void r8u_call_0033057c(void * p0);
extern void * r8u_call_0035e344(u32 p0);
extern void * r8u_call_003f5104(void * p0, void * p1);
extern void * r8u_call_003f59bc(void * p0, void * p1, void * p2);
extern u8 r8u_data_004caa78[];
extern u8 r8u_data_004caa88[];
extern u8 r8u_data_004cbd88[];
extern u8 r8u_data_004f0a04[];
extern u8 r8u_fnaddr_003f4a7c[];

void r8u_fn_001abc78(s32 value, R8uV001abc78_0 * other)
{
    R8uV001abc78_4 * ptr = 0;
    R8uV001abc78_5 * ptr2 = 0;
    u32 * ptr3 = 0;
    u32 tmp = 0;
    u32 ptr4[2];
    u8 * ptr5 = 0;
    u8 ptr6[4];
    void * tmp2 = 0;
    u32 tmp3 = 0;
    u32 * ptr7 = 0;
    u32 * ptr8 = 0;
    u32 tmp4 = 0;
    R8uV001abc78_0 * ptr9 = 0;

    (void)ptr5;
    (void)tmp3;
    (void)ptr7;
    (void)ptr8;
    (void)tmp4;
    (void)ptr9;

    r8u_call_003304e0(r8u_data_004f0a04);
    r8u_call_00257a28(other);
    other->f_138 = other->f_138 | 0x200;
    r8u_call_001aba10(value,value + 0x30,value + 0x18);
    ptr5 = r8u_data_004cbd88;
    tmp4 = 0;
    tmp2 = 0;
    tmp3 = 0;
    ptr7 = (r8u_u32a *)&tmp2;
    ptr8 = (r8u_u32a *)&tmp2;
    tmp = r8u_call_001b5e60();
    ptr = (void *)r8u_call_003f5104(ptr6,&tmp);
    if (((void *)&tmp2 == ptr) || (tmp < (u32)ptr->f_10)) {
        ptr4[0] = tmp;
        ptr4[1] = 0;
        ptr = (void *)r8u_call_003f59bc(ptr6,ptr,ptr4);
    }
    ptr2 = (void *)r8u_call_0035e344(0xc);
    GT_STORE_P(ptr2->f_0 , r8u_data_004caa88);
    ptr3 = ptr4 + 2;
    GT_STORE_P(ptr2->f_4 , r8u_fnaddr_003f4a7c);
    ptr2->f_8 = 0;
    GT_STORE_P(ptr->f_14 , ptr2);
    ptr5 = r8u_data_004caa78;
    ptr9 = other;
    r8u_call_001a531c(value,ptr3);
    r8u_vcfn_001abc78_1(GT_LOAD_P(void, GT_LOAD_P(R8uV001abc78_3, other->f_0)->f_164), other, value);
    r8u_call_001a5314(value,ptr3);
    r8u_call_00257970(other);
    r8u_call_00277e84();
    ptr5 = r8u_data_004caa78;
    r8u_call_001f982c(ptr3);
    r8u_call_0033057c(r8u_data_004f0a04);
    return;
}