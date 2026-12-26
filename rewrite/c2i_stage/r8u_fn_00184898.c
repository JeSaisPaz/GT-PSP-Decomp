/* GT PSP EBOOT 0x00184898 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u64 r8u_call_00181dc8(void * p0);
extern void r8u_call_0018282c(u32 p0, u32 p1);
extern u32 r8u_call_00183a74(u32 p0, void * p1);
extern u32 r8u_call_00332170(void * p0, void * p1, u32 p2);
extern u32 r8u_call_0035c804(void * p0, u32 p1);
extern void r8u_call_0038142c(void * p0, void * p1);
extern void r8u_call_00381eb8(void * p0, void * p1, void * p2);
extern void r8u_call_00384f44(void * p0, void * p1);
extern u8 r8u_data_0049f960[];
extern u8 r8u_data_00570fd0[];
extern u8 r8u_data_00570fdc[];

void r8u_fn_00184898(R8uV00184898_1 * value, u32 value2)
{
    s32 tmp = 0;
    void * tmp2 = 0;
    u32 tmp3 = 0;
    u32 tmp4 = 0;
    R8uV00184898_2 * ptr = 0;
    R8uV00184898_3 * ptr2 = 0;
    u32 * ptr3 = 0;
    s32 tmp5 = 0;
    u64 tmp6 = 0;
    u8 tmp7 = 0;
    u8 tmp8 = 0;
    u8 tmp9 = 0;
    u8 tmp10 = 0;
    void * tmp11 = 0;
    void * tmp12 = 0;
    u32 tmp13 = 0;
    u32 tmp14 = 0;
    GT_PTR32(unsigned char) ptr4[3];
    s32 tmp15 = 0;

    r8u_call_00384f44(&tmp12,(void *)(((u8 *)value)+ 4));
    r8u_call_00381eb8(&tmp11,r8u_data_0049f960,&tmp10);
    tmp2 = tmp12;
    tmp4 = *(u32 *)(void *)((u8 *)(tmp12) - 12);
    tmp13 = tmp4;
    tmp3 = *(u32 *)(void *)((u8 *)(tmp11) - 12);
    tmp14 = tmp3;
    ptr = (R8uV00184898_2 *)&tmp14;
    if (tmp4 <= tmp3) {
        ptr = (R8uV00184898_2 *)&tmp13;
    }
    tmp = r8u_call_00332170(tmp12,tmp11,ptr->f_0);
    tmp5 = tmp4 - tmp3;
    if (tmp != 0) {
        tmp5 = tmp;
    }
    if ((void *)((void *)(r8u_off((void *)(tmp11), -12))) != (void *)r8u_data_00570fd0) {
        tmp15 = r8u_call_0035c804((void *)(r8u_off((void *)(tmp11), -4)),0xffffffff);
        if (tmp15 < 1) {
            r8u_call_0038142c((void *)((void *)(r8u_off((void *)(tmp11), -12))),&tmp9);
            tmp2 = tmp12;
        }  else {
            tmp2 = tmp12;
        }
    }
    if (((void *)((void *)(r8u_off((void *)(tmp2), -12))) != (void *)r8u_data_00570fd0) && (tmp = r8u_call_0035c804((void *)(r8u_off((void *)(tmp2), -4)),0xffffffff), tmp < 1)) {
        r8u_call_0038142c((void *)((void *)(r8u_off((void *)(tmp2), -12))),&tmp8);
    }
    if (tmp5 == 0) {
        GT_STORE_P(ptr4[0], r8u_data_00570fdc);
        r8u_call_00183a74(value2,ptr4);
        tmp15 = r8u_call_00183a74(value2,ptr4);
        if (tmp15 == 0x101) {
            ptr2 = GT_LOAD_P(R8uV00184898_3, value->f_c);
            tmp6 = r8u_call_00181dc8(GT_LOAD_P(u8, ptr4[0]));
            ptr2->f_0 = tmp6;
        }
        r8u_call_0018282c(value2,1);
        ptr3 = (void *)(GT_LOAD_P(u8, ptr4[0]) + -0xc);
        if ((ptr3 != (void *)r8u_data_00570fd0) && (tmp15 = r8u_call_0035c804(GT_LOAD_P(u8, ptr4[0]) + -4,0xffffffff), tmp15 < 1)) {
            r8u_call_0038142c(ptr3,&tmp7);
        }
    }
    return;
}