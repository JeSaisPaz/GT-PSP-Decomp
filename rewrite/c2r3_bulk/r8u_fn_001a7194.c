/* GT PSP EBOOT 0x001a7194 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void r8u_call_00257a78(u32 p0, void * p1);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern u32 r8u_call_00257c20(u32 p0, u32 p1);
extern void r8u_call_003304e0(void * p0);
extern void r8u_call_0033057c(void * p0);
extern void r8u_call_00358078(u32 p0, u32 p1);
extern u8 r8u_data_004f09dc[];

void r8u_fn_001a7194(s32 value, R8uV001a7194_0 * other, R8uV001a7194_0 * third)
{
    s32 tmp = 0;

    r8u_call_003304e0(r8u_data_004f09dc);
    if (other->f_0 != 0) {
        tmp = r8u_call_00257c20(0xc,4);
        if (tmp + 8 != 0) {
            r8u_call_00257a78(tmp + 8,other);
        }
        r8u_call_00358078(tmp,value + 0x178);
    }
    if (other != third) {
        r8u_call_00257ad8(other,third->f_0);
    }
    r8u_call_0033057c(r8u_data_004f09dc);
    return;
}