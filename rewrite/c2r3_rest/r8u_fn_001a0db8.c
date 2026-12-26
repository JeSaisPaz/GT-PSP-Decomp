/* GT PSP EBOOT 0x001a0db8 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_call_001af560(void * p0, void * p1);
extern void * r8u_call_001b9608(void * p0);
extern void r8u_call_001ecaa4(void * p0);
extern void r8u_call_001ecaf4(void * p0, void * p1);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_00257b7c(void * p0);
extern void r8u_call_0033367c(void * p0, u32 p1, void * p2, void * p3, void * p4, void * p5);
extern void * r8u_call_00345634(u32 p0);
extern u32 r8u_call_0035c804(void * p0, u32 p1);
extern void r8u_call_0038142c(void * p0, void * p1);
extern void r8u_call_00384f44(void * p0, void * p1);
extern u32 r8u_scalar_00565524;
extern u8 r8u_data_004a0d10[];
extern u8 r8u_data_004a0ee8[];
extern u8 r8u_data_00570fd0[];

void r8u_fn_001a0db8(R8uV001a0db8_0 * value)
{
    void * tmp = 0;
    void * tmp2 = 0;
    void * tmp3 = 0;
    u8 tmp4 = 0;
    u8 ptr[3];
    u32 tmp5 = 0;
    void * tmp6 = 0;
    void * tmp7 = 0;
    u8 ptr2[128];
    s32 tmp8 = 0;

    tmp = r8u_call_00345634(r8u_scalar_00565524);
    tmp2 = r8u_call_001b9608(value);
    r8u_call_001af560(&tmp7,tmp2);
    tmp3 = tmp7;
    r8u_call_00384f44(&tmp6,(void *)(((u8 *)value)+ 0x130));
    r8u_call_0033367c(ptr2,0x80,r8u_data_004a0ee8,tmp3,tmp,tmp6);
    if (((void *)((void *)(r8u_off((void *)(tmp6), -12))) != (void *)r8u_data_00570fd0) && (tmp8 = r8u_call_0035c804((void *)(r8u_off((void *)(tmp6), -4)),0xffffffff), tmp8 < 1)) {
        r8u_call_0038142c((void *)((void *)(r8u_off((void *)(tmp6), -12))),ptr);
    }
    if (((void *)((void *)(r8u_off((void *)(tmp7), -12))) != (void *)r8u_data_00570fd0) && (tmp8 = r8u_call_0035c804((void *)(r8u_off((void *)(tmp7), -4)),0xffffffff), tmp8 < 1)) {
        r8u_call_0038142c((void *)((void *)(r8u_off((void *)(tmp7), -12))),&tmp4);
    }
    r8u_call_001ecaa4(&tmp5);
    if ((void *)((void *)(((u8 *)value)+ 0x150)) != (void *)&tmp5) {
        r8u_call_00257ad8((void *)((void *)(((u8 *)value)+ 0x150)),tmp5);
    }
    r8u_call_002579ec(&tmp5);
    tmp3 = GT_LOAD_P(void, value->f_150);
    if (tmp3 == 0) {
        r8u_call_00257b7c(r8u_data_004a0d10);
    }
    r8u_call_001ecaf4(tmp3,ptr2);
    return;
}