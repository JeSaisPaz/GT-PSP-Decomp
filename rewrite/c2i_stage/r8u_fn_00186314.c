/* GT PSP EBOOT 0x00186314 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_call_0018544c(void * p0, void * p1);
extern void r8u_call_0018552c(void * p0, void * p1);
extern void r8u_call_00186220(void * p0, u32 p1);
extern void r8u_call_001b659c(void * p0);
extern u32 r8u_call_001c7f70(u32 p0);
extern u32 r8u_call_001c7fe4(void * p0, u32 p1);
extern void r8u_call_00257b7c(void * p0);
extern u32 r8u_call_0035c804(void * p0, u32 p1);
extern void r8u_call_0038142c(void * p0, void * p1);
extern u8 r8u_data_0049f9b4[];
extern u8 r8u_data_00570fd0[];

void r8u_fn_00186314(R8uV00186314_0 * value)
{
    u32 tmp = 0;
    s32 tmp2 = 0;
    u8 tmp3 = 0;
    u8 ptr[3];
    void * tmp4 = 0;
    GT_PTR32(void) ptr2[2];

    r8u_call_001b659c(value);
    tmp2 = value->f_1e0;
    if (tmp2 == 0) {
        r8u_call_00257b7c(r8u_data_0049f9b4);
    }
    r8u_call_001c7fe4(&tmp4,tmp2);
    r8u_call_0018552c(value,&tmp4);
    if ((void *)((void *)(r8u_off((void *)(tmp4), -12))) == (void *)r8u_data_00570fd0) {
        tmp2 = value->f_1e0;
    }  else {
        tmp2 = r8u_call_0035c804((void *)(r8u_off((void *)(tmp4), -4)),0xffffffff);
        if (tmp2 < 1) {
            r8u_call_0038142c((void *)((void *)(r8u_off((void *)(tmp4), -12))),ptr);
            tmp2 = value->f_1e0;
        }  else {
            tmp2 = value->f_1e0;
        }
    }
    if (tmp2 == 0) {
        r8u_call_00257b7c(r8u_data_0049f9b4);
    }
    tmp = r8u_call_001c7f70(tmp2);
    r8u_call_00186220(value,tmp);
    r8u_call_0018544c(ptr2,value);
    if (*(s32 *)(void *)((u8 *)GT_LOAD_P(void, ptr2[0]) - 0xc) == 0) {
        value->f_1e8 = 1;
    }
    if (((void *)(GT_LOAD_P(void, ptr2[0]) + -0xc) != (void *)r8u_data_00570fd0) && (tmp2 = r8u_call_0035c804(GT_LOAD_P(void, ptr2[0]) + -4,0xffffffff), tmp2 < 1)) {
        r8u_call_0038142c((void *)(GT_LOAD_P(void, ptr2[0]) + -0xc),&tmp3);
    }
    return;
}