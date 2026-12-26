/* GT PSP EBOOT 0x00192f6c - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void * r8u_call_00191da8(u32 p0);
extern void r8u_call_00192570(void * p0, u32 p1);
extern void r8u_call_00192f50(u32 p0, void * p1);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257a78(void * p0, u32 p1);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_00257b7c(void * p0);
extern u8 r8u_data_004a03bc[];

void r8u_fn_00192f6c(R8uV00192f6c_0 * self, u32 value2, s32 value3, u32 value4)
{
    R8uV00192f6c_0 * ptr = 0;
    s32 tmp = 0;
    u8 ptr2[12];

    if (value3 == 0) {
        r8u_call_00192570(&tmp, value2);
        if (tmp == 0) {
            r8u_call_00257b7c(r8u_data_004a03bc);
        }
        ptr = (void *)r8u_call_00191da8(tmp);
        if (ptr != self) {
            r8u_call_00257ad8(self,ptr->f_0);
        }
    }  else {
        if (value3 != 1) {
            return;
        }
        r8u_call_00192570(&tmp, value2);
        r8u_call_00257a78(ptr2,value4);
        if (tmp == 0) {
            r8u_call_00257b7c(r8u_data_004a03bc);
        }
        r8u_call_00192f50(tmp,ptr2);
        r8u_call_002579ec(ptr2);
    }
    r8u_call_002579ec(&tmp);
    return;
}