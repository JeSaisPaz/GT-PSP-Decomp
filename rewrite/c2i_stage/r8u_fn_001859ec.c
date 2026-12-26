/* GT PSP EBOOT 0x001859ec - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_00167c0c(void * p0);
extern void r8u_call_00179548(void * p0);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00331254(void * p0, u32 p1, u32 p2);
extern u32 r8u_call_0035c804(void * p0, u32 p1);
extern void r8u_call_0038142c(void * p0, void * p1);
extern void r8u_call_003eaa84(void * p0, u32 p1, void * p2);
extern u8 r8u_data_004b8030[];
extern u8 r8u_data_004b826c[];
extern u8 r8u_data_004ca158[];
extern u8 r8u_data_00570fd0[];

u32 r8u_fn_001859ec(R8uV001859ec_0 * self)
{
    void * tmp = 0;
    u32 * ptr = 0;
    u8 tmp2 = 0;
    u8 tmp3 = 0;
    u8 tmp4 = 0;
    u8 ptr2[13];
    s32 tmp5 = 0;

    GT_STORE_P(self->f_0 , r8u_data_004b8030);
    ptr = (void *)(GT_LOAD_P(void, self->f_1f4) + -0xc);
    GT_STORE_P(self->f_38 , r8u_data_004b826c);
    if ((ptr != (void *)r8u_data_00570fd0) && (tmp5 = r8u_call_0035c804(GT_LOAD_P(void, self->f_1f4) + -4,0xffffffff), tmp5 < 1)) {
        r8u_call_0038142c(ptr,ptr2);
    }
    r8u_call_002579ec((void *)(((u32 *)self)+ 0x78));
    GT_STORE_P(self->f_f0 , r8u_data_004ca158);
    r8u_call_003eaa84(GT_LOAD_P(void, self->f_1d4),self->f_1d8,&tmp4);
    tmp = GT_LOAD_P(void, self->f_1d4);
    if (tmp != 0) {
        r8u_call_00331254(tmp,((self->f_1dc - tmp5) >> 2) << 2,4);
    }
    r8u_call_003eaa84(GT_LOAD_P(void, self->f_1bc),self->f_1c0,&tmp3);
    tmp = GT_LOAD_P(void, self->f_1bc);
    if (tmp != 0) {
        r8u_call_00331254(tmp,((self->f_1c4 - tmp5) >> 2) << 2,4);
    }
    ptr = (void *)(GT_LOAD_P(void, self->f_120) + -0xc);
    if ((ptr != (void *)r8u_data_00570fd0) && (tmp5 = r8u_call_0035c804(GT_LOAD_P(void, self->f_120) + -4,0xffffffff), tmp5 < 1)) {
        r8u_call_0038142c(ptr,&tmp2);
    }
    r8u_call_00179548((void *)(((u32 *)self)+ 0x3c));
    r8u_call_00167c0c(self);
    r8u_call_00331254(self,0x200,4);
    return 0;
}