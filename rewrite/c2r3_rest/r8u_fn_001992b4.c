/* GT PSP EBOOT 0x001992b4 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001b659c(u32 p0);
extern void r8u_call_00265b3c(void * p0, void * p1);
extern void r8u_call_00265d68(void * p0);
extern u32 r8u_call_00277fd0(u32 p0, u32 p1, void * p2);
extern u8 r8u_data_004a0864[];
extern u8 r8u_data_004a0870[];
extern u8 r8u_data_004a0880[];
extern u8 r8u_data_004a0890[];

void r8u_fn_001992b4(s32 value)
{
    u8 ptr[4];
    u8 ptr2[4];
    u8 ptr3[4];
    u8 ptr4[4];

    r8u_call_001b659c(value);
    r8u_call_00265b3c(ptr4,r8u_data_004a0864);
    r8u_call_00277fd0(value,value + 0x160,ptr4);
    r8u_call_00265d68(ptr4);
    r8u_call_00265b3c(ptr3,r8u_data_004a0870);
    r8u_call_00277fd0(value,value + 0x164,ptr3);
    r8u_call_00265d68(ptr3);
    r8u_call_00265b3c(ptr2,r8u_data_004a0880);
    r8u_call_00277fd0(value,value + 0x168,ptr2);
    r8u_call_00265d68(ptr2);
    r8u_call_00265b3c(ptr,r8u_data_004a0890);
    r8u_call_00277fd0(value,value + 0x16c,ptr);
    r8u_call_00265d68(ptr);
    return;
}