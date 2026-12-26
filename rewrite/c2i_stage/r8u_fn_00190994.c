/* GT PSP EBOOT 0x00190994 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_00190574(u32 p0, u32 p1);
extern u32 r8u_call_001908a8(u32 p0);
extern void r8u_call_00190954(void * p0, u32 p1);
extern void r8u_call_0020abb4(void * p0, u32 p1);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ab8(void * p0, void * p1);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_00257b7c(void * p0, u32 p1);
extern u8 r8u_data_004a01dc[];

void r8u_fn_00190994(u32 * self, u32 value2, s32 value3, u32 value4)
{
    u32 tmp = 0;
    s32 tmp2 = 0;
    s32 tmp3 = 0;
    u32 tmp4 = 0;
    u32 ptr[4];

    if (value3 == 0) {
        r8u_call_00190954(&tmp3, value2);
        if (tmp3 == 0) {
            r8u_call_00257b7c(r8u_data_004a01dc, 0);
        }
        tmp4 = r8u_call_001908a8(tmp3);
        r8u_call_00257ab8(ptr,&tmp4);
        if (self != (void *)ptr) {
            r8u_call_00257ad8(self,ptr[0]);
        }
        r8u_call_002579ec(ptr);
        r8u_call_002579ec(&tmp3);
    }  else if (value3 == 1) {
        r8u_call_00190954(&tmp2, value2);
        if (tmp2 == 0) {
            r8u_call_00257b7c(r8u_data_004a01dc,value4);
        }
        r8u_call_0020abb4(&tmp,value4);
        r8u_call_00190574(tmp2,tmp);
        r8u_call_002579ec(&tmp);
        r8u_call_002579ec(&tmp2);
    }
    return;
}