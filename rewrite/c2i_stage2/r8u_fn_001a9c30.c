/* GT PSP EBOOT 0x001a9c30 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001a2b34(void * p0, void * p1);
extern u32 r8u_call_001a6658(void * p0, u32 p1);
extern void r8u_call_001a7370(void * p0, u32 p1);
extern void r8u_call_001a7dcc(u32 p0, void * p1);
extern void r8u_call_001a7f68(u32 p0);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_00257b7c(void * p0, u32 p1);
extern u8 r8u_data_004a10c4[];

void r8u_fn_001a9c30(void * self, u32 value2, s32 value3, R8uV001a9c30_0 * fourth)
{
    u32 tmp = 0;
    s32 tmp2 = 0;
    u8 ptr[8];

    if (value3 == 0) {
        r8u_call_001a7370(&tmp2, value2);
        if (tmp2 == 0) {
            r8u_call_00257b7c(r8u_data_004a10c4,0);
        }
        r8u_call_001a6658(&tmp,tmp2);
        if ((void *)self != (void *)&tmp) {
            r8u_call_00257ad8(self,tmp);
        }
        r8u_call_002579ec(&tmp);
        r8u_call_002579ec(&tmp2);
    }  else if (0 < value3) {
        r8u_call_001a7370(&tmp2, value2);
        if (fourth->f_0 == 0) {
            if (tmp2 == 0) {
                r8u_call_00257b7c(r8u_data_004a10c4, 0);
            }
            r8u_call_001a7f68(tmp2);
        }  else {
            r8u_call_001a2b34(ptr,fourth);
            if (tmp2 == 0) {
                r8u_call_00257b7c(r8u_data_004a10c4, 0);
            }
            r8u_call_001a7dcc(tmp2,ptr);
            r8u_call_002579ec(ptr);
        }
        r8u_call_002579ec(&tmp2);
    }
    return;
}