/* GT PSP EBOOT 0x00448c3c - translated from EBOOT decompilation */
#include "r8u_t09.h"

extern void r8u_call_00314e40(void * p0);
extern u32 r8u_call_0036041c(void * p0);
extern void r8u_call_00360494(void * p0);
extern u32 r8u_scalar_0057338c;
extern u32 r8u_scalar_00573394;
extern u8 r8u_data_0048f168[];
extern u8 r8u_data_00573368[];
extern u8 r8u_data_0057338c[];
extern u8 r8u_scalar_00573368;
extern GT_PTR32(void) r8u_scalar_00573390;

void * r8u_fn_00448c3c(void)
{
    s32 tmp;

    if ((r8u_scalar_00573368 == '\0') && (tmp = r8u_call_0036041c(r8u_data_00573368), tmp != 0)) {
        GT_STORE_P(r8u_scalar_00573390, r8u_data_0048f168);
        r8u_scalar_00573394 = 0;
        r8u_scalar_0057338c = 0;
        r8u_call_00314e40(r8u_data_0057338c);
        r8u_call_00360494(r8u_data_00573368);
    }
    return r8u_data_0057338c;
}