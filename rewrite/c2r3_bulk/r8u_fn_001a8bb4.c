/* GT PSP EBOOT 0x001a8bb4 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void r8u_call_001dbaac(u32 p0, void * p1, void * p2);
extern void r8u_call_00381eb8(u32 p0, void * p1, void * p2);
extern u8 r8u_data_0048874c[];
extern u8 r8u_data_004a110c[];
extern u8 r8u_data_004a1114[];
extern u8 r8u_data_004a111c[];
extern u8 r8u_data_004a1128[];

u32 r8u_fn_001a8bb4(u32 value, R8uV001a8bb4_0 * value2)
{
    u8 tmp = 0;
    u8 tmp2 = 0;
    u8 tmp3 = 0;
    u8 tmp4 = 0;
    u8 ptr[4];
    u8 ptr2[4];
    u8 ptr3[4];

    if ((value2->f_c0 == 0) || (value2->f_fc == '\0')) {
        r8u_call_00381eb8(value,r8u_data_0048874c,&tmp);
    }  else {
        r8u_call_001dbaac(value2->f_c0,ptr2,ptr3);
        if (value2->f_f0 == 0) {
            if (value2->f_f4 == 0) {
                r8u_call_00381eb8(value,r8u_data_004a110c,ptr);
            }  else {
                r8u_call_00381eb8(value,r8u_data_004a1114,&tmp4);
            }
        }  else if (value2->f_f4 == 0) {
            r8u_call_00381eb8(value,r8u_data_004a111c,&tmp3);
        }  else {
            r8u_call_00381eb8(value,r8u_data_004a1128,&tmp2);
        }
    }
    return value;
}