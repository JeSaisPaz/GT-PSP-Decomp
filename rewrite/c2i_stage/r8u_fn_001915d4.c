/* GT PSP EBOOT 0x001915d4 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_call_001912d8(u32 p0);
extern void r8u_call_001912f4(u32 p0, u32 p1);
extern void r8u_call_00191460(void * p0, u32 p1);
extern void r8u_call_0020abb4(void * p0, void * p1);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ab8(void * p0, void * p1);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_00257b7c(void * p0, void * p1);
extern u8 r8u_data_004a0294[];

void r8u_fn_001915d4(u32 * self, u32 value2, s32 value3, R8uV001915d4_0 * fourth)
{
    u32 tmp = 0;
    s32 tmp2 = 0;
    s32 tmp3 = 0;
    s32 tmp4 = 0;
    u32 tmp5 = 0;
    u32 ptr[3];

    if (value3 == 0) {
        r8u_call_00191460(&tmp4, value2);
        if (tmp4 == 0) {
            r8u_call_00257b7c(r8u_data_004a0294, (void *)0);
        }
        tmp5 = r8u_call_001912d8(tmp4);
        r8u_call_00257ab8(ptr,&tmp5);
        if (self != (void *)ptr) {
            r8u_call_00257ad8(self,ptr[0]);
        }
        r8u_call_002579ec(ptr);
        r8u_call_002579ec(&tmp4);
    }  else if (value3 == 1) {
        if (fourth->f_0 == 0) {
            r8u_call_00191460(&tmp3, value2);
            if (tmp3 == 0) {
                r8u_call_00257b7c(r8u_data_004a0294, (void *)0);
            }
            r8u_call_001912f4(tmp3,0);
            r8u_call_002579ec(&tmp3);
        }  else {
            r8u_call_00191460(&tmp2, value2);
            if (tmp2 == 0) {
                r8u_call_00257b7c(r8u_data_004a0294,fourth);
            }
            r8u_call_0020abb4(&tmp,fourth);
            r8u_call_001912f4(tmp2,tmp);
            r8u_call_002579ec(&tmp);
            r8u_call_002579ec(&tmp2);
        }
    }
    return;
}