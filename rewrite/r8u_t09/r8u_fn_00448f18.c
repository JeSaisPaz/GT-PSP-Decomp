/* GT PSP EBOOT 0x00448f18 - translated from EBOOT decompilation */
#include "r8u_t09.h"

extern u32 r8u_call_0036041c(void * p0);
extern void r8u_call_00360494(void * p0);
extern u32 r8u_scalar_00571878;
extern u32 r8u_scalar_0057187c;
extern u32 r8u_scalar_00571880;
extern u8 r8u_data_00571290[];
extern u8 r8u_data_00571878[];
extern u8 r8u_scalar_00571290;

void * r8u_fn_00448f18(void)
{
    s32 tmp;

    if ((r8u_scalar_00571290 == '\0') && (tmp = r8u_call_0036041c(r8u_data_00571290), tmp != 0)) {
        r8u_scalar_00571880 = 0;
        r8u_scalar_0057187c = 0;
        r8u_scalar_00571878 = 0;
        r8u_call_00360494(r8u_data_00571290);
    }
    return r8u_data_00571878;
}