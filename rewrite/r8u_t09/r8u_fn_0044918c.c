/* GT PSP EBOOT 0x0044918c - translated from EBOOT decompilation */
#include "r8u_t09.h"

extern u32 r8u_call_0036041c(void * p0);
extern void r8u_call_00360494(void * p0);
extern u32 r8u_scalar_005733a8;
extern u32 r8u_scalar_005733b0;
extern u32 r8u_scalar_005733b4;
extern u32 r8u_scalar_005733b8;
extern u32 r8u_scalar_005733c0;
extern u32 r8u_scalar_005733c4;
extern u32 r8u_scalar_005733c8;
extern u32 r8u_scalar_005733d0;
extern u32 r8u_scalar_005733d4;
extern u8 r8u_data_0048f168[];
extern u8 r8u_data_004d5298[];
extern u8 r8u_data_00573370[];
extern u8 r8u_data_005733a4[];
extern u8 r8u_scalar_00573370;
extern GT_PTR32(void) r8u_scalar_005733a4;
extern GT_PTR32(void) r8u_scalar_005733ac;

void * r8u_fn_0044918c(void)
{
    s32 tmp;

    if ((r8u_scalar_00573370 == '\0') && (tmp = r8u_call_0036041c(r8u_data_00573370), tmp != 0)) {
        GT_STORE_P(r8u_scalar_005733ac, r8u_data_0048f168);
        r8u_scalar_005733a8 = 0;
        r8u_scalar_005733b0 = 0;
        r8u_scalar_005733b8 = 0;
        r8u_scalar_005733c8 = 0;
        r8u_scalar_005733b4 = 0;
        r8u_scalar_005733c4 = 0;
        r8u_scalar_005733c0 = 0;
        r8u_scalar_005733d0 = 0;
        GT_STORE_P(r8u_scalar_005733a4, r8u_data_004d5298);
        r8u_scalar_005733d4 = 0;
        r8u_call_00360494(r8u_data_00573370);
    }
    return r8u_data_005733a4;
}