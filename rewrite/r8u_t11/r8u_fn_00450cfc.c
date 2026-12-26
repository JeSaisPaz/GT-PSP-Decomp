/* GT PSP EBOOT 0x00450cfc - translated from EBOOT decompilation */
#include "r8u_t11.h"

extern void r8u_call_00356a30(void * p0);
extern u8 r8u_data_004b17d0[];

void r8u_fn_00450cfc(R8uV00450cfc_0 * value, u32 value2)
{
    if (value->f_78 == 0) {
        value->f_14 = value2 | 1;
    }  else {
        value->f_14 = value2;
    }
    if (((value->f_10) & value->f_14) != 0) {
        r8u_call_00356a30(r8u_data_004b17d0);
    }
    return;
}