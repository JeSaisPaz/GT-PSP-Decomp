/* GT PSP EBOOT 0x00198b44 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ab8(void * p0, void * p1);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_00257b7c(void * p0);
extern void * r8u_call_00257c20(u32 p0, u32 p1);
extern void r8u_call_00272aa0(void * p0);
extern void r8u_call_00331254(void * p0, u32 p1, u32 p2);
extern void r8u_call_003816b0(void * p0, void * p1, void * p2);
extern void r8u_call_00381af4(void * p0, u32 p1, void * p2, void * p3);
extern u8 r8u_data_004a07d4[];
extern u8 r8u_data_004a083c[];
extern GT_PTR32(void) r8u_scalar_00000000;

u32 r8u_fn_00198b44(R8uV00198b44_2 * self, u32 value2, u32 value3)
{
  (void) value2;
  (void) value3;
    R8uV00198b44_0 * tmp = 0;
    R8uV00198b44_1 * ptr = 0;
    R8uV00198b44_1 * ptr2 = 0;
    void * tmp2 = 0;
    R8uV00198b44_4 * ptr3 = 0;
    u32 tmp3 = 0;
    u32 tmp4 = 0;
    u8 tmp5 = 0;
    u8 ptr4[3];
    u8 ptr5[4];
    s32 tmp6 = 0;
    u32 tmp7 = 0;
    u8 ptr6[4];
    void * ptr7 = 0;
    void * ptr8 = 0;
    void * ptr9 = 0;
    s32 cnt = 0;
    s32 tmp8 = 0;
    s32 tmp9 = 0;

    (void)tmp2;

    tmp8 = r8u_vcfn_00198b44_1(GT_LOAD_P(void, GT_LOAD_P(R8uV00198b44_3, self->f_0)->f_10c), self);
    if ((tmp8 != 0) && (GT_LOAD_P(void, self->f_24) != 0)) {
        tmp = GT_LOAD_P(R8uV00198b44_0, self->f_28);
        if (tmp == 0) {
            r8u_call_00257b7c(r8u_data_004a083c);
        }
        tmp4 = (s32)(((u8 *)GT_LOAD_P(void, tmp->f_18) - (u8 *)GT_LOAD_P(void, tmp->f_14)) >> 2);
        cnt = tmp4 + 1;
        ptr7 = 0;
        ptr8 = 0;
        ptr9 = 0;
        ptr = (void *)r8u_call_00257c20(cnt * 4,4);
        ptr9 = (void *)((u8 *)ptr + cnt * 4);
        ptr7 = ptr;
        ptr8 = ptr;
        r8u_call_00272aa0(ptr5);
        r8u_call_00381af4(ptr,cnt,ptr5,ptr4);
        r8u_call_002579ec(ptr5);
        ptr = ptr7;
        tmp6 = self->f_1c;
        ptr8 = (void *)((u8 *)ptr7 + cnt * 4);
        r8u_call_00257ab8(&tmp7,&tmp6);
        if (ptr != (void *)&tmp7) {
            r8u_call_00257ad8(ptr,tmp7);
        }
        r8u_call_002579ec(&tmp7);
        if (tmp4 != 0) {
            tmp3 = 0;
            tmp9 = 4;
            tmp = GT_LOAD_P(R8uV00198b44_0, self->f_28);
            while( 1 ) {
                ptr = (void *)(((u8 *)ptr7) + tmp9);
                tmp3 = tmp3 + 1;
                ptr2 = (void *)((u8 *)GT_LOAD_P(void, tmp->f_14) + (tmp9 - 4));
                tmp9 = tmp9 + 4;
                if (ptr != ptr2) {
                    r8u_call_00257ad8(ptr,ptr2->f_0);
                }
                if (tmp4 <= tmp3) break;
                tmp = GT_LOAD_P(R8uV00198b44_0, self->f_28);
            }
        }
        r8u_call_00272aa0(ptr6);
        ptr3 = (void *)GT_LOAD_P(void, self->f_24);
        if (ptr3 == 0) {
            r8u_call_00257b7c(r8u_data_004a07d4);
            tmp = (R8uV00198b44_0 *)GT_LOAD_P(void, r8u_scalar_00000000);
        }  else {
            tmp = GT_LOAD_P(R8uV00198b44_0, ptr3->f_0);
        }
        r8u_vcfn_00198b44_2(GT_LOAD_P(void, tmp->f_cc), ptr3, ptr6,( ((u8 *)ptr8) - ((u8 *)ptr7)) >> 2, ptr7);
        r8u_call_002579ec(ptr6);
        r8u_call_003816b0(ptr7,ptr8,&tmp5);
        if (ptr7 != 0) {
            r8u_call_00331254(ptr7,((((u8 *)ptr9) - ((u8 *)ptr7)) >> 2) << 2,4);
        }
    }
    return 1;
}