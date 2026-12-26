/* GT PSP EBOOT 0x0019f348 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern u32 r8u_call_001c2610(u32 p0, void * p1, void * p2, void * p3);
extern void r8u_call_001c5c34(void * p0);
extern u32 r8u_call_001ecb04(u32 p0, u32 p1, void *, void *);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257b7c(void * p0);
extern u8 r8u_data_004a0d1c[];

s32 r8u_fn_0019f348(R8uV0019f348_0 * value, R8uV0019f348_1 * other, R8uV0019f348_2 * third, R8uV0019f348_1 * fourth)
{
    s32 tmp = 0;
    s32 ptr[4];

    fourth->f_0 = 0;
    third->f_0 = 0;
    if ((value->f_150 == 0) || (tmp = r8u_call_001ecb04(value->f_150,other->f_0, third, fourth), tmp == 0)) {
        r8u_call_001c5c34(ptr);
        if (ptr[0] == 0) {
            r8u_call_00257b7c(r8u_data_004a0d1c);
        }
        tmp = r8u_call_001c2610(ptr[0],other,third,fourth);
        r8u_call_002579ec(ptr);
    }
    return tmp;
}