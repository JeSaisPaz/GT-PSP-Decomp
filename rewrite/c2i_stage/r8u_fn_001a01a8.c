/* GT PSP EBOOT 0x001a01a8 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ab8(void * p0, void * p1);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern u32 r8u_call_003f2204(void * p0, u32 p1);

u32 r8u_fn_001a01a8(void * value, u32 * other, u32 value3)
{
    R8uV001a01a8_0 * tmp = 0;
    u32 tmp2 = 0;
    void * tmp3 = 0;
    u32 ptr[3];
    s32 tmp4 = 0;

    tmp4 = r8u_call_003f2204((void *)(((u8 *)value)+ 0x154),value3);
    if ((void *)(((u8 *)value)+ 0x158 )== tmp4) {
        tmp2 = 0;
    }  else if (GT_LOAD_P(R8uV001a01a8_1, tmp->f_14) == 0) {
        tmp2 = 0;
    }  else if (GT_LOAD_P(R8uV001a01a8_1, tmp->f_14)->f_4 == 0) {
        tmp2 = 0;
    }  else {
        tmp3 = GT_LOAD_P(R8uV001a01a8_1, tmp->f_14);
        if (tmp3 == 0) {
            tmp2 = 0;
        }  else {
            r8u_call_00257ab8(ptr,&tmp3);
            if (other != (void *)ptr) {
                r8u_call_00257ad8(other,ptr[0]);
            }
            r8u_call_002579ec(ptr);
            tmp2 = 1;
        }
    }
    return tmp2;
}