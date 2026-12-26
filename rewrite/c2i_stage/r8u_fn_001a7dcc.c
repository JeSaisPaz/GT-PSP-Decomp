/* GT PSP EBOOT 0x001a7dcc - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001a2a7c(void * p0);
extern void r8u_call_001a2c20(u32 p0, u32 p1);
extern u32 r8u_call_001a30d4(u32 p0);
extern u32 r8u_call_001a3120(u32 p0);
extern void r8u_call_001a31c8(u32 p0, void * p1);
extern void r8u_call_001a3644(void * p0, u32 p1);
extern void r8u_call_001a41c4(u32 p0, void * p1);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_00257b7c(void * p0);
extern void r8u_call_0031847c(void);
extern void r8u_call_003304e0(void * p0);
extern void r8u_call_0033057c(void * p0);
extern u8 r8u_data_004a10ac[];
extern u8 r8u_data_004f0acc[];

void r8u_fn_001a7dcc(R8uV001a7dcc_0 * value, R8uV001a7dcc_1 * other)
{
    s32 tmp = 0;
    u8 tmp2 = 0;
    u32 tmp3 = 0;
    s32 tmp4 = 0;
    s32 * ptr = 0;
    s32 tmp5 = 0;
    s32 ptr2[3];

    ptr = (void *)((void *)(((u8 *)value)+ 0x68));
    r8u_call_001a2a7c(ptr2);
    r8u_call_003304e0(r8u_data_004f0acc);
    if ((void *)ptr2 != ptr) {
        r8u_call_00257ad8(ptr2,value->f_68);
    }
    if (ptr2[0] != 0) {
        tmp2 = r8u_call_001a3120((u32) ptr2[0]); /* a0 = the holder (lw a0,4(sp)) */
        value->f_6c = tmp2;
    }
    r8u_call_001a3644(&tmp5,0);
    if (ptr != (void *)&tmp5) {
        r8u_call_00257ad8(ptr,tmp5);
    }
    r8u_call_002579ec(&tmp5);
    r8u_call_0033057c(r8u_data_004f0acc);
    r8u_call_0031847c();
    if (ptr2[0] != 0) {
        r8u_call_001a41c4(ptr2[0],value);
    }
    tmp = ptr2[0];
    tmp4 = other->f_0;
    if (tmp4 == 0) {
        if (ptr2[0] == 0) {
            r8u_call_00257b7c(r8u_data_004a10ac);
        }
        r8u_call_001a2c20(tmp,0);
    }  else {
        if (ptr2[0] == 0) {
            r8u_call_00257b7c(r8u_data_004a10ac);
            tmp4 = other->f_0;
        }
        if (tmp4 == 0) {
            r8u_call_00257b7c(r8u_data_004a10ac);
        }
        tmp3 = r8u_call_001a30d4(tmp4);
        r8u_call_001a2c20(tmp,tmp3);
    }
    if (ptr2[0] != 0) {
        r8u_call_001a31c8(ptr2[0],value);
    }
    r8u_call_003304e0(r8u_data_004f0acc);
    if (ptr != (void *)ptr2) {
        r8u_call_00257ad8(ptr,ptr2[0]);
    }
    r8u_call_0033057c(r8u_data_004f0acc);
    r8u_call_002579ec(ptr2);
    return;
}