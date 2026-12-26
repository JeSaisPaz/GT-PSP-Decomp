/* GT PSP EBOOT 0x0044062c - translated from EBOOT decompilation */
#include "r8u_t05.h"

extern u32 r8u_call_0036041c(void * p0);
extern void r8u_call_00360494(void * p0);
extern u32 r8u_scalar_0057329c;
extern u8 r8u_data_004d3988[];
extern u8 r8u_data_00570fc8[];
extern u8 r8u_data_0057329c[];
extern u8 r8u_data_005732a8[];
extern u8 r8u_scalar_00570fc8;
extern GT_PTR32(void) r8u_scalar_005732a0;
extern GT_PTR32(void) r8u_scalar_005732a4;

void * r8u_fn_0044062c(void)
{
    s32 tmp;

    if ((r8u_scalar_00570fc8 == '\0') && (tmp = r8u_call_0036041c(r8u_data_00570fc8), tmp != 0)) {
        GT_STORE_P(r8u_scalar_005732a4, r8u_data_004d3988);
        GT_STORE_P(r8u_scalar_005732a0, r8u_data_005732a8);
        r8u_scalar_0057329c = 0;
        r8u_call_00360494(r8u_data_00570fc8);
    }
    return r8u_data_0057329c;
}