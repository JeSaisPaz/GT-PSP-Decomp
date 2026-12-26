/* GT PSP EBOOT 0x00448cb4 - translated from EBOOT decompilation */
#include "r8u_t09.h"

extern void r8u_call_00314e40(void * p0);
extern u32 r8u_call_0036041c(void * p0);
extern void r8u_call_00360494(void * p0);
extern u32 r8u_scalar_00573398;
extern u32 r8u_scalar_005733a0;
extern u8 r8u_data_0048f168[];
extern u8 r8u_data_00573360[];
extern u8 r8u_data_00573398[];
extern u8 r8u_scalar_00573360;
extern GT_PTR32(void) r8u_scalar_0057339c;

void * r8u_fn_00448cb4(void)
{
    s32 tmp;

    if ((r8u_scalar_00573360 == '\0') && (tmp = r8u_call_0036041c(r8u_data_00573360), tmp != 0)) {
        GT_STORE_P(r8u_scalar_0057339c, r8u_data_0048f168);
        r8u_scalar_005733a0 = 0;
        r8u_scalar_00573398 = 0;
        r8u_call_00314e40(r8u_data_00573398);
        r8u_call_00360494(r8u_data_00573360);
    }
    return r8u_data_00573398;
}