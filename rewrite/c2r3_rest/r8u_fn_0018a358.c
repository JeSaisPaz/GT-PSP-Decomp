/* GT PSP EBOOT 0x0018a358 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_call_001898d4(u32 p0, u32 p1);
extern void r8u_call_0018a170(void * p0, u32 p1);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_00257b7c(void * p0);
extern void r8u_call_00281b1c(void * p0, u32 p1);
extern u8 r8u_data_0049fc7c[];
extern u8 r8u_data_0049fcb8[];

void r8u_fn_0018a358(void * self, u32 value2, u32 value3, R8uV0018a358_0 * fourth)
{
    u32 tmp = 0;
    R8uV0018a358_0 * ptr = 0;
    u32 tmp2 = 0;
    s32 ptr2[3];

    (void)value3;

    r8u_call_0018a170(ptr2, value2);
    if (ptr2[0] == 0) {
        r8u_call_00257b7c(r8u_data_0049fcb8);
    }
    ptr = (void *)GT_LOAD_P(R8uV0018a358_1, fourth->f_0);
    if (ptr == 0) {
        r8u_call_00257b7c(r8u_data_0049fc7c);
    }
    tmp = r8u_vcfn_0018a358_1(GT_LOAD_P(void, GT_LOAD_P(R8uV0018a358_1, ptr->f_0)->f_3c), ptr);
    tmp = r8u_call_001898d4(ptr2[0],tmp);
    r8u_call_002579ec(ptr2);
    r8u_call_00281b1c(&tmp2,tmp);
    if ((void *)self != (void *)&tmp2) {
        r8u_call_00257ad8(self,tmp2);
    }
    r8u_call_002579ec(&tmp2);
    return;
}