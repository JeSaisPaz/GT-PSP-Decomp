/* GT PSP EBOOT 0x00193b2c - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_00190d78(void * p0);
extern void r8u_call_00257930(u32 p0);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00331254(void * p0, u32 p1, u32 p2);
extern void r8u_call_003ecf4c(void * p0, u32 p1, void * p2);
extern u8 r8u_data_004c7e20[];
extern u8 r8u_data_004c8078[];

u32 r8u_fn_00193b2c(R8uV00193b2c_0 * self)
{
    void * tmp = 0;
    R8uV00193b2c_1 * ptr = 0;
    s32 tmp2 = 0;
    u8 ptr2[16];

    GT_STORE_P(self->f_0 , r8u_data_004c7e20);
    GT_STORE_P(self->f_38 , r8u_data_004c8078);
    r8u_call_002579ec((void *)(((u32 *)self)+ 0x61));
    r8u_call_002579ec((void *)(((u32 *)self)+ 0x60));
    if (self != (void *)0xfffffea8) {
        ptr = (void *)(((u32 *)self)+ 0x59);
        tmp2 = 2;
        if ((void *)(((u32 *)self)+ 0x56 )== (void *)(((u32 *)self)+ 0x5c)) {
            tmp2 = self->f_154;
            goto label_00193bdc;
        }
        do {
            r8u_call_003ecf4c(GT_LOAD_P(void, ptr->f_0),ptr->f_4,ptr2);
            tmp = GT_LOAD_P(void, ptr->f_0);
            if (tmp != 0) {
                r8u_call_00331254(tmp,((ptr->f_8 - (s32) r8u_ptr_word(tmp)) >> 2) << 2,4);
            }
            tmp2 = tmp2 + -1;
            ptr = (void *)(((s32 *)ptr)+ -3);
        }  while (tmp2 != 0);
    }
    tmp2 = self->f_154;
    label_00193bdc: if (tmp2 != 0) {
        r8u_call_00257930(self->f_154);
    }
    r8u_call_00190d78(self);
    r8u_call_00331254(self,400,4);
    return 0;
}