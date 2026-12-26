/* GT PSP EBOOT 0x00440884 - translated from EBOOT decompilation */
#include "r8u_t05.h"

extern u32 r8u_call_0036041c(void * p0);
extern void r8u_call_00360494(void * p0);
extern u32 r8u_scalar_0057328c;
extern u8 r8u_data_004d3988[];
extern u8 r8u_data_00570fc0[];
extern u8 r8u_data_0057328c[];
extern u8 r8u_data_00573298[];
extern u8 r8u_scalar_00570fc0;
extern GT_PTR32(void) r8u_scalar_00573290;
extern GT_PTR32(void) r8u_scalar_00573294;

void * r8u_fn_00440884(void)
{
    s32 tmp;

    if ((r8u_scalar_00570fc0 == '\0') && (tmp = r8u_call_0036041c(r8u_data_00570fc0), tmp != 0)) {
        GT_STORE_P(r8u_scalar_00573294, r8u_data_004d3988);
        GT_STORE_P(r8u_scalar_00573290, r8u_data_00573298);
        r8u_scalar_0057328c = 0;
        r8u_call_00360494(r8u_data_00570fc0);
    }
    return r8u_data_0057328c;
}