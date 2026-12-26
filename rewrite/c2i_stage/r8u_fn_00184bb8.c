/* GT PSP EBOOT 0x00184bb8 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_0018282c(u32 p0, u32 p1);
extern u32 r8u_call_00183a74(u32 p0, void * p1);
extern u32 r8u_call_00332170(void * p0, void * p1, u32 p2);
extern u32 r8u_call_0035c804(void * p0, u32 p1);
extern float r8u_call_0036dec8(u32 p0, u32 p1);
extern u64 r8u_call_00373bf4(void * p0);
extern void r8u_call_0038142c(void * p0, void * p1);
extern void r8u_call_00381eb8(void * p0, void * p1, void * p2);
extern void r8u_call_00384f44(void * p0, void * p1);
extern u8 r8u_data_0049f960[];
extern u8 r8u_data_00570fd0[];
extern u8 r8u_data_00570fdc[];

void r8u_fn_00184bb8(R8uV00184bb8_1 * value, u32 value2)
{
    s32 tmp = 0;
    void * tmp2 = 0;
    u32 tmp3 = 0;
    u32 tmp4 = 0;
    R8uV00184bb8_2 * ptr = 0;
    R8uV00184bb8_2 * ptr2 = 0;
    s32 tmp5 = 0;
    u32 tmp6 = 0;
    u64 tmp7 = 0;
    u8 tmp8 = 0;
    u8 tmp9 = 0;
    u8 tmp10 = 0;
    u8 tmp11 = 0;
    void * tmp12 = 0;
    void * tmp13 = 0;
    u32 tmp14 = 0;
    u32 tmp15 = 0;
    GT_PTR32(unsigned char) ptr3[3];
    s32 tmp16 = 0;

    r8u_call_00384f44(&tmp13,(void *)(((u8 *)value)+ 4));
    r8u_call_00381eb8(&tmp12,r8u_data_0049f960,&tmp11);
    tmp2 = tmp13;
    tmp4 = *(u32 *)(void *)((u8 *)(tmp13) - 12);
    tmp14 = tmp4;
    tmp3 = *(u32 *)(void *)((u8 *)(tmp12) - 12);
    tmp15 = tmp3;
    ptr = (R8uV00184bb8_2 *)&tmp15;
    if (tmp4 <= tmp3) {
        ptr = (R8uV00184bb8_2 *)&tmp14;
    }
    tmp = r8u_call_00332170(tmp13,tmp12,ptr->f_0);
    tmp5 = tmp4 - tmp3;
    if (tmp != 0) {
        tmp5 = tmp;
    }
    if ((void *)((void *)(r8u_off((void *)(tmp12), -12))) != (void *)r8u_data_00570fd0) {
        tmp16 = r8u_call_0035c804((void *)(r8u_off((void *)(tmp12), -4)),0xffffffff);
        if (tmp16 < 1) {
            r8u_call_0038142c((void *)((void *)(r8u_off((void *)(tmp12), -12))),&tmp10);
            tmp2 = tmp13;
        }  else {
            tmp2 = tmp13;
        }
    }
    if (((void *)((void *)(r8u_off((void *)(tmp2), -12))) != (void *)r8u_data_00570fd0) && (tmp = r8u_call_0035c804((void *)(r8u_off((void *)(tmp2), -4)),0xffffffff), tmp < 1)) {
        r8u_call_0038142c((void *)((void *)(r8u_off((void *)(tmp2), -12))),&tmp9);
    }
    if (tmp5 == 0) {
        GT_STORE_P(ptr3[0], r8u_data_00570fdc);
        r8u_call_00183a74(value2,ptr3);
        tmp16 = r8u_call_00183a74(value2,ptr3);
        if (tmp16 == 0x101) {
            ptr2 = GT_LOAD_P(R8uV00184bb8_2, value->f_c);
            tmp7 = r8u_call_00373bf4(GT_LOAD_P(u8, ptr3[0]));
            tmp6 = gt_fpu_bits(r8u_call_0036dec8((s32)tmp7,(s32)((u64)tmp7 >> 0x20)));
            ptr2->f_0 = tmp6;
        }
        r8u_call_0018282c(value2,1);
        ptr2 = (void *)(GT_LOAD_P(u8, ptr3[0]) + -0xc);
        if ((ptr2 != (void *)r8u_data_00570fd0) && (tmp16 = r8u_call_0035c804(GT_LOAD_P(u8, ptr3[0]) + -4,0xffffffff), tmp16 < 1)) {
            r8u_call_0038142c(ptr2,&tmp8);
        }
    }
    return;
}