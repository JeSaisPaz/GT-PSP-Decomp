/* GT PSP EBOOT 0x0018c720 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_00179548(void * p0);
extern void r8u_call_00191714(void * p0);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ab8(void * p0, void * p1);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_00331254(void * p0, u32 p1, u32 p2);
extern u32 r8u_call_0035c804(void * p0, u32 p1);
extern void r8u_call_0038142c(void * p0, void * p1);
extern void r8u_call_003eaa84(void * p0, u32 p1, void * p2);
extern u8 r8u_data_004c8840[];
extern u8 r8u_data_004c8a9c[];
extern u8 r8u_data_004ca158[];
extern u8 r8u_data_004f2ed8[];
extern u8 r8u_data_00570fd0[];

void r8u_fn_0018c720(R8uV0018c720_0 * self)
{
    R8uV0018c720_1 * ptr = 0;
    void * tmp = 0;
    u32 * ptr2 = 0;
    u32 * ptr3 = 0;
    u32 * ptr4 = 0;
    u8 tmp2 = 0;
    u8 tmp3 = 0;
    u8 tmp4 = 0;
    u8 tmp5 = 0;
    u32 ptr5[3];
    u32 tmp6 = 0;
    s32 tmp7 = 0;

    ptr4 = (void *)(((u32 *)self)+ 0x4b);
    GT_STORE_P(self->f_0 , r8u_data_004c8840);
    GT_STORE_P(self->f_38 , r8u_data_004c8a9c);
    r8u_call_00257ab8(ptr5,r8u_data_004f2ed8);
    if (ptr4 != (void *)ptr5) {
        r8u_call_00257ad8(ptr4,ptr5[0]);
    }
    r8u_call_002579ec(ptr5);
    ptr3 = (void *)(((u32 *)self)+ 0x10a);
    if (self != (void *)0xfffffdd8) {
        while ((void *)(((u32 *)self)+ 0x8a )!= tmp6) {
            ptr = (void *)(((u32 *)ptr3)+ -1);
            ptr3 = (void *)(((u32 *)ptr3)+ -1);
            ptr2 = (void *)(GT_LOAD_P(void, ptr->f_0) + -0xc);
            if (ptr2 != (void *)r8u_data_00570fd0) {
                tmp7 = r8u_call_0035c804(GT_LOAD_P(void, ptr->f_0) + -4,0xffffffff);
                if (tmp7 < 1) {
                    r8u_call_0038142c(ptr2,&tmp5);
                }
            }
        }
    }
    GT_STORE_P(self->f_130 , r8u_data_004ca158);
    r8u_call_003eaa84(GT_LOAD_P(void, self->f_214),self->f_218,&tmp4);
    tmp = GT_LOAD_P(void, self->f_214);
    if (tmp != 0) {
        r8u_call_00331254(tmp,((self->f_21c - tmp7) >> 2) << 2,4);
    }
    r8u_call_003eaa84(GT_LOAD_P(void, self->f_1fc),self->f_200,&tmp3);
    tmp = GT_LOAD_P(void, self->f_1fc);
    if (tmp != 0) {
        r8u_call_00331254(tmp,((self->f_204 - tmp7) >> 2) << 2,4);
    }
    ptr3 = (void *)(GT_LOAD_P(void, self->f_160) + -0xc);
    if ((ptr3 != (void *)r8u_data_00570fd0) && (tmp7 = r8u_call_0035c804(GT_LOAD_P(void, self->f_160) + -4,0xffffffff), tmp7 < 1)) {
        r8u_call_0038142c(ptr3,&tmp2);
    }
    r8u_call_00179548((void *)(((u32 *)self)+ 0x4c));
    r8u_call_002579ec(ptr4);
    r8u_call_00191714(self);
    r8u_call_00331254(self,0x4d0,4);
    return;
}