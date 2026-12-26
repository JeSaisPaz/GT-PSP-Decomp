/* GT PSP EBOOT 0x001ab6a0 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001a1cf0(void * p0);
extern void r8u_call_001ab5e8(void * p0, u32 p1);
extern u32 r8u_call_001c1d04(void * p0, u32 p1, void * p2);
extern void r8u_call_001c5c34(void * p0);
extern void r8u_call_001de350(void * p0);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_00257b7c(void * p0);
extern void r8u_call_00265b3c(void * p0, void * p1);
extern void r8u_call_00265d68(void * p0);
extern u32 r8u_call_00277fd0(void * p0, void * p1, void * p2);
extern u32 r8u_call_0035c804(void * p0, u32 p1);
extern void r8u_call_0038142c(void * p0, void * p1);
extern void r8u_call_00381eb8(void * p0, void * p1, void * p2);
extern void r8u_call_003f6998(void * p0, u32 p1);
extern u8 r8u_data_004a10d4[];
extern u8 r8u_data_004a1170[];
extern u8 r8u_data_004a118c[];
extern u8 r8u_data_004a11dc[];
extern u8 r8u_data_004a11ec[];
extern u8 r8u_data_004a11f8[];
extern u8 r8u_data_00570fd0[];

void r8u_fn_001ab6a0(R8uV001ab6a0_1 * value)
{
    void * tmp = 0;
    u32 tmp2 = 0;
    u8 tmp3 = 0;
    u8 ptr[3];
    u8 ptr2[4];
    u8 ptr3[4];
    void * tmp4 = 0;
    u32 tmp5 = 0;
    s32 tmp6 = 0;
    R8uV001ab6a0_0 * tmp7 = 0;
    s32 tmp8 = 0;
    s32 tmp9 = 0;

    r8u_call_001c5c34(&tmp6);
    if (tmp6 == 0) {
        r8u_call_00257b7c(r8u_data_004a118c);
    }
    r8u_call_00381eb8(&tmp4,r8u_data_004a11dc,ptr);
    r8u_call_001c1d04(&tmp5,tmp6,&tmp4);
    if ((void *)((void *)(((u8 *)value)+ 0xb8)) != (void *)&tmp5) {
        r8u_call_00257ad8((void *)((void *)(((u8 *)value)+ 0xb8)),tmp5);
    }
    r8u_call_002579ec(&tmp5);
    if (((void *)((void *)(r8u_off((void *)(tmp4), -12))) != (void *)r8u_data_00570fd0) && (tmp9 = r8u_call_0035c804((void *)(r8u_off((void *)(tmp4), -4)),0xffffffff), tmp9 < 1)) {
        r8u_call_0038142c((void *)((void *)(r8u_off((void *)(tmp4), -12))),&tmp3);
    }
    r8u_call_001a1cf0(&tmp7);
    tmp = GT_LOAD_P(void, value->f_b8);
    if (tmp == 0) {
        r8u_call_00257b7c(r8u_data_004a10d4);
    }
    r8u_call_00265b3c(ptr3,r8u_data_004a11ec);
    r8u_call_00277fd0(tmp,&tmp7,ptr3);
    r8u_call_00265d68(ptr3);
    GT_STORE_P(value->f_bc , tmp7);
    r8u_call_001de350(&tmp8);
    tmp = tmp7;
    if (tmp7 == 0) {
        r8u_call_00257b7c(r8u_data_004a1170);
    }
    r8u_call_00265b3c(ptr2,r8u_data_004a11f8);
    r8u_call_00277fd0(tmp,&tmp8,ptr2);
    r8u_call_00265d68(ptr2);
    if (tmp8 == 0) {
        if (tmp7 == 0) {
            r8u_call_00257b7c(r8u_data_004a1170);
            tmp2 = 0x8fbf0000;
        }  else {
            tmp2 = tmp7->f_f4;
        }
        value->f_c0 = tmp2;
    }  else {
        value->f_c0 = tmp8;
    }
    r8u_call_001ab5e8(value,1);
    r8u_call_003f6998((void *)(((u8 *)value)+ 300),10);
    r8u_call_002579ec(&tmp8);
    r8u_call_002579ec(&tmp7);
    r8u_call_002579ec(&tmp6);
    return;
}