/* GT PSP EBOOT 0x00184264 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_call_00181d80(void * p0);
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

void r8u_fn_00184264(R8uV00184264_1 * value, u32 value2)
{
    u16 tmp = 0;
    s32 tmp2 = 0;
    void * tmp3 = 0;
    u32 tmp4 = 0;
    u32 tmp5 = 0;
    R8uV00184264_2 * ptr = 0;
    R8uV00184264_3 * ptr2 = 0;
    u32 * ptr3 = 0;
    s32 tmp6 = 0;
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
    tmp3 = tmp12;
    tmp5 = *(u32 *)(void *)((u8 *)(tmp12) - 12);
    tmp13 = tmp5;
    tmp4 = *(u32 *)(void *)((u8 *)(tmp11) - 12);
    tmp14 = tmp4;
    ptr = (R8uV00184264_2 *)&tmp14;
    if (tmp5 <= tmp4) {
        ptr = (R8uV00184264_2 *)&tmp13;
    }
    tmp2 = r8u_call_00332170(tmp12,tmp11,ptr->f_0);
    tmp6 = tmp5 - tmp4;
    if (tmp2 != 0) {
        tmp6 = tmp2;
    }
    if ((void *)((void *)(r8u_off((void *)(tmp11), -12))) != (void *)r8u_data_00570fd0) {
        tmp15 = r8u_call_0035c804((void *)(r8u_off((void *)(tmp11), -4)),0xffffffff);
        if (tmp15 < 1) {
            r8u_call_0038142c((void *)((void *)(r8u_off((void *)(tmp11), -12))),&tmp9);
            tmp3 = tmp12;
        }  else {
            tmp3 = tmp12;
        }
    }
    if (((void *)((void *)(r8u_off((void *)(tmp3), -12))) != (void *)r8u_data_00570fd0) && (tmp2 = r8u_call_0035c804((void *)(r8u_off((void *)(tmp3), -4)),0xffffffff), tmp2 < 1)) {
        r8u_call_0038142c((void *)((void *)(r8u_off((void *)(tmp3), -12))),&tmp8);
    }
    if (tmp6 == 0) {
        GT_STORE_P(ptr4[0], r8u_data_00570fdc);
        r8u_call_00183a74(value2,ptr4);
        tmp15 = r8u_call_00183a74(value2,ptr4);
        if (tmp15 == 0x101) {
            ptr2 = GT_LOAD_P(R8uV00184264_3, value->f_c);
            tmp = r8u_call_00181d80(GT_LOAD_P(u8, ptr4[0]));
            ptr2->f_0 = tmp;
        }
        r8u_call_0018282c(value2,1);
        ptr3 = (void *)(GT_LOAD_P(u8, ptr4[0]) + -0xc);
        if ((ptr3 != (void *)r8u_data_00570fd0) && (tmp15 = r8u_call_0035c804(GT_LOAD_P(u8, ptr4[0]) + -4,0xffffffff), tmp15 < 1)) {
            r8u_call_0038142c(ptr3,&tmp7);
        }
    }
    return;
}