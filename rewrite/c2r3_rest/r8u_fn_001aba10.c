/* GT PSP EBOOT 0x001aba10 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_0017476c(u32 p0, void * p1);
extern void r8u_call_001f982c(void * p0);
extern u32 r8u_call_001fadfc(void);
extern void r8u_call_0031847c(void);
extern void r8u_call_003304e0(void * p0);
extern void r8u_call_0033057c(void * p0);
extern void r8u_call_00331254(void * p0, u32 p1, u32 p2);
extern void * r8u_call_0035e344(u32 p0);
extern void r8u_call_003f4b48(void * p0, void * p1, void * p2);
extern void * r8u_call_003f5104(void * p0, void * p1);
extern void * r8u_call_003f59bc(void * p0, void * p1, void * p2);
extern u32 r8u_call_003f5b6c(void * p0, void * p1, void * p2);
extern void r8u_call_003f79d8(void * p0, void * p1, void * p2);
extern void * r8u_call_003f7b38(void * p0, void * p1);
extern u8 r8u_data_004caab8[];
extern u8 r8u_data_004caac8[];
extern u8 r8u_data_004cbd88[];
extern u8 r8u_data_004f0a7c[];
extern u8 r8u_data_004f0aa4[];
extern u8 r8u_fnaddr_003f4a30[];

void r8u_fn_001aba10(R8uV001aba10_3 * value, R8uV001aba10_4 * other, R8uV001aba10_4 * third)
{
    R8uV001aba10_6 * ptr = 0;
    R8uV001aba10_7 * ptr2 = 0;
    R8uV001aba10_8 * ptr3 = 0;
    R8uV001aba10_6 * ptr4 = 0;
    s32 * ptr5 = 0;
    R8uV001aba10_0 * tmp = 0;
    R8uV001aba10_6 * ptr6 = 0;
    u8 ptr7[4];
    u32 tmp2 = 0;
    u32 ptr8[2];
    R8uV001aba10_6 * ptr9 = 0;
    R8uV001aba10_6 * ptr10 = 0;
    void * tmp3 = 0;
    u8 * ptr11 = 0;
    u8 ptr12[4];
    void * tmp4 = 0;
    u32 tmp5 = 0;
    u32 * ptr13 = 0;
    u32 * ptr14 = 0;
    u32 tmp6 = 0;

    (void)tmp5;
    (void)ptr13;
    (void)ptr14;
    (void)tmp6;

    ptr11 = r8u_data_004cbd88;
    tmp6 = 0;
    tmp4 = 0;
    tmp5 = 0;
    ptr13 = (r8u_u32a *)&tmp4;
    ptr14 = (r8u_u32a *)&tmp4;
    tmp2 = r8u_call_001fadfc();
    ptr2 = (void *)r8u_call_003f5104(ptr12,&tmp2);
    if (((void *)&tmp4 == ptr2) || (tmp2 < (u32)ptr2->f_10)) {
        ptr8[1] = 0;
        ptr8[0] = tmp2;
        ptr2 = (void *)r8u_call_003f59bc(ptr12,ptr2,ptr8);
    }
    ptr3 = (void *)r8u_call_0035e344(0xc);
    GT_STORE_P(ptr3->f_0 , r8u_data_004caac8);
    GT_STORE_P(ptr3->f_4 , r8u_fnaddr_003f4a30);
    ptr3->f_8 = 0;
    GT_STORE_P(ptr2->f_14 , ptr3);
    ptr11 = r8u_data_004caab8;
    r8u_call_0017476c(value->f_14,&ptr11);
    ptr9 = 0;
    ptr10 = 0;
    tmp3 = 0;
    r8u_call_003304e0(r8u_data_004f0aa4);
    if ((void *)&ptr9 != other) {
        r8u_call_003f7b38(&ptr9,other);
    }
    r8u_call_0033057c(r8u_data_004f0aa4);
    r8u_call_003f5b6c(third,GT_LOAD_P(void, third->f_0),GT_LOAD_P(void, third->f_4));
    ptr = ptr10;
    if (ptr9 != ptr10) {
        tmp = GT_LOAD_P(R8uV001aba10_0, ptr9->f_0);
        ptr6 = ptr9;
        while( 1 ) {
            if (((tmp->f_138) & 0x200) == 0) {
                ptr4 = GT_LOAD_P(void, third->f_4);
                if (ptr4 == GT_LOAD_P(void, third->f_8)) {
                    r8u_call_003f79d8(third,GT_LOAD_P(void, third->f_4),ptr6);
                }  else {
                    ptr5 = 0;
                    if (ptr4 != 0) {
                        GT_STORE_P(ptr4->f_0 , tmp);
                        ptr5 = GT_LOAD_P(void, third->f_4);
                    }
                    GT_STORE_P(third->f_4 , (void *)(((s32 *)ptr5)+ 1));
                }
            }
            ptr6 = (void *)(((s32 *)ptr6)+ 1);
            if (ptr == ptr6) break;
            tmp = GT_LOAD_P(R8uV001aba10_0, ptr6->f_0);
        }
    }
    r8u_call_003304e0(r8u_data_004f0aa4);
    if (other != third) {
        r8u_call_003f7b38(other,third);
    }
    r8u_call_0033057c(r8u_data_004f0aa4);
    r8u_call_003304e0(r8u_data_004f0a7c);
    value->f_3c = 1;
    r8u_call_0033057c(r8u_data_004f0a7c);
    r8u_call_0031847c();
    r8u_call_003f4b48(ptr9,ptr10,ptr7);
    if (ptr9 != 0) {
        r8u_call_00331254(ptr9,(((u8 *)(tmp3) - ((u8 *)ptr9)) >> 2) << 2,4);
    }
    ptr11 = r8u_data_004caab8;
    r8u_call_001f982c(&ptr11);
    return;
}