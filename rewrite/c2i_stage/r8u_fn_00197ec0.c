/* GT PSP EBOOT 0x00197ec0 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257a78(void * p0, void * p1);
extern void r8u_call_00257ab8(void * p0, void * p1);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_00257b7c(void * p0);
extern void * r8u_call_00257c20(u32 p0, u32 p1);
extern void r8u_call_00272aa0(void * p0);
extern void r8u_call_00331254(void * p0, u32 p1, u32 p2);
extern void r8u_call_003816b0(void * p0, void * p1, void * p2);
extern void r8u_call_00381af4(void * p0, void * p1, void * p2, void * p3);
extern u8 r8u_data_004a06e0[];
extern void *r8u_scalar_00000000;

u32 r8u_fn_00197ec0(R8uV00197ec0_2 * value)
{
    R8uV00197ec0_3 * ptr = 0;
    R8uV00197ec0_3 * ptr2 = 0;
    void * tmp = 0;
    void * tmp2 = 0;
    R8uV00197ec0_0 * tmp3 = 0;
    u32 tmp4 = 0;
    u8 tmp5 = 0;
    u8 ptr3[3];
    u8 ptr4[4];
    u32 tmp6 = 0;
    u32 tmp7 = 0;
    R8uV00197ec0_1 * ptr5 = 0;
    u8 ptr6[4];
    R8uV00197ec0_3 * ptr7 = 0;
    R8uV00197ec0_3 * ptr8 = 0;
    u32 * ptr9 = 0;
    s32 tmp8 = 0;
    s32 tmp9 = 0;

    (void)tmp2;

    r8u_call_00257a78(&ptr5,(void *)(((u8 *)value)+ 0x38));
    if (ptr5 != 0) {
        tmp3 = (((u8 *)(GT_LOAD_P(void, value->f_30)) - (u8 *)(GT_LOAD_P(R8uV00197ec0_0, value->f_2c))) >> 2) + 1;
        ptr7 = 0;
        ptr8 = 0;
        ptr9 = 0;
        ptr = (void *)r8u_call_00257c20(tmp8 * 4,4);
        ptr9 = r8u_word_ptr((void *)(((u32 *)ptr)+ tmp3));
        ptr7 = ptr;
        ptr8 = ptr;
        r8u_call_00272aa0(ptr4);
        r8u_call_00381af4(ptr,tmp3,ptr4,ptr3);
        r8u_call_002579ec(ptr4);
        ptr = ptr7;
        tmp6 = value->f_28;
        ptr8 = r8u_word_ptr((void *)(((u32 *)ptr7)+ tmp3));
        r8u_call_00257ab8(&tmp7,&tmp6);
        if (ptr != (void *)&tmp7) {
            r8u_call_00257ad8(ptr,tmp7);
        }
        r8u_call_002579ec(&tmp7);
        tmp3 = GT_LOAD_P(R8uV00197ec0_0, value->f_2c);
        tmp = GT_LOAD_P(void, value->f_30);
        tmp4 = 0;
        tmp9 = 4;
        while (ptr = (void *)(tmp9 + -4 + tmp3), tmp4 < (u32)(((u8 *)(tmp) - (u8 *)(tmp3)) >> 2)) {
            tmp4 = tmp4 + 1;
            ptr2 = (void *)(((u8 *)ptr7) + tmp9);
            tmp9 = tmp9 + 4;
            if (ptr2 != ptr) {
                r8u_call_00257ad8(ptr2,ptr->f_0);
                tmp = GT_LOAD_P(void, value->f_30);
                tmp3 = GT_LOAD_P(R8uV00197ec0_0, value->f_2c);
            }
        }
        r8u_call_00272aa0(ptr6);
        if (ptr5 == 0) {
            r8u_call_00257b7c(r8u_data_004a06e0);
            tmp3 = r8u_scalar_00000000;
        }  else {
            tmp3 = GT_LOAD_P(R8uV00197ec0_0, ptr5->f_0);
        }
        r8u_vcfn_00197ec0_1(GT_LOAD_P(void, tmp3->f_cc), ptr5, ptr6,( ((u8 *)ptr8) - ((u8 *)ptr7)) >> 2, ptr7);
        r8u_call_002579ec(ptr6);
        r8u_call_003816b0(ptr7,ptr8,&tmp5);
        if (ptr7 != 0) {
            r8u_call_00331254(ptr7,((((u8 *)ptr9) - ((u8 *)ptr7)) >> 2) << 2,4);
        }
    }
    r8u_call_002579ec(&ptr5);
    return 0;
}