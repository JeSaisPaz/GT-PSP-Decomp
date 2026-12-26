/* GT PSP EBOOT 0x001ab1cc - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_0017476c(u32 p0, void * p1);
extern void r8u_call_001a7370(void * p0, u32 p1);
extern void r8u_call_001f982c(void * p0);
extern u32 r8u_call_001f9934(void);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257a78(void * p0, u32 p1);
extern void r8u_call_00257b7c(void * p0);
extern void * r8u_call_0035e344(u32 p0);
extern void * r8u_call_003f5104(void * p0, void * p1);
extern void * r8u_call_003f59bc(void * p0, void * p1, void * p2);
extern u8 r8u_data_004a10c4[];
extern u8 r8u_data_004cad68[];
extern u8 r8u_data_004cad78[];
extern u8 r8u_data_004cbd88[];
extern u8 r8u_fnaddr_003f6d84[];

void r8u_fn_001ab1cc(u32 value, u32 value2, s32 value3, u32 value4)
{
    R8uV001ab1cc_3 * ptr = 0;
    R8uV001ab1cc_4 * ptr2 = 0;
    u32 tmp = 0;
    R8uV001ab1cc_2 * tmp2 = 0;
    u32 ptr3[2];
    u8 * ptr4 = 0;
    u8 ptr5[4];
    void * tmp3 = 0;
    u32 tmp4 = 0;
    u32 * ptr6 = 0;
    u32 * ptr7 = 0;
    u32 tmp5 = 0;
    u8 ptr8[4];

    (void)value;
    (void)ptr4;
    (void)tmp4;
    (void)ptr6;
    (void)ptr7;
    (void)tmp5;

    if (value3 == 1) {
        r8u_call_001a7370(&tmp2, value2);
        ptr4 = r8u_data_004cbd88;
        tmp5 = 0;
        tmp3 = 0;
        tmp4 = 0;
        ptr6 = (r8u_u32a *)&tmp3;
        ptr7 = (r8u_u32a *)&tmp3;
        tmp = r8u_call_001f9934();
        ptr = (void *)r8u_call_003f5104(ptr5,&tmp);
        if (((void *)&tmp3 == ptr) || (tmp < (u32)ptr->f_10)) {
            ptr3[0] = tmp;
            ptr3[1] = 0;
            ptr = (void *)r8u_call_003f59bc(ptr5,ptr,ptr3);
        }
        ptr2 = (void *)r8u_call_0035e344(0xc);
        GT_STORE_P(ptr2->f_0 , r8u_data_004cad78);
        GT_STORE_P(ptr2->f_4 , r8u_fnaddr_003f6d84);
        ptr2->f_8 = 0;
        GT_STORE_P(ptr->f_14 , ptr2);
        ptr4 = r8u_data_004cad68;
        r8u_call_00257a78(ptr8,value4);
        if (tmp2 == 0) {
            r8u_call_00257b7c(r8u_data_004a10c4);
        }
        r8u_call_0017476c(tmp2->f_14,ptr3 + 2);
        ptr4 = r8u_data_004cad68;
        r8u_call_002579ec(ptr8);
        r8u_call_001f982c(ptr3 + 2);
        r8u_call_002579ec(&tmp2);
    }
    return;
}