/* GT PSP EBOOT 0x00441270 - translated from EBOOT decompilation */
#include "r8u_t05.h"

extern u32 r8u_call_0036041c(void * p0);
extern void r8u_call_00360494(void * p0);
extern u32 r8u_scalar_0057328c;
extern u32 r8u_scalar_0057329c;
extern u32 r8u_scalar_005732ac;
extern u32 r8u_scalar_005732d8;
extern u32 r8u_scalar_00573314;
extern u8 r8u_data_004d3988[];
extern u8 r8u_data_004d3994[];
extern u8 r8u_data_004d39a0[];
extern u8 r8u_data_00570f50[];
extern u8 r8u_data_00570f58[];
extern u8 r8u_data_00570f90[];
extern u8 r8u_data_00570f98[];
extern u8 r8u_data_00570fa0[];
extern u8 r8u_data_00570fa8[];
extern u8 r8u_data_00570fc0[];
extern u8 r8u_data_00570fc8[];
extern u8 r8u_data_0057328c[];
extern u8 r8u_data_00573298[];
extern u8 r8u_data_0057329c[];
extern u8 r8u_data_005732a8[];
extern u8 r8u_data_005732ac[];
extern u8 r8u_data_005732b8[];
extern u8 r8u_data_005732d8[];
extern u8 r8u_data_005732e4[];
extern u8 r8u_data_00573314[];
extern u8 r8u_data_00573320[];
extern u8 r8u_scalar_00570f50;
extern u8 r8u_scalar_00570f58;
extern u8 r8u_scalar_00570f90;
extern u8 r8u_scalar_00570f98;
extern u8 r8u_scalar_00570fa0;
extern u8 r8u_scalar_00570fa8;
extern u8 r8u_scalar_00570fc0;
extern u8 r8u_scalar_00570fc8;
extern GT_PTR32(void) r8u_scalar_00573290;
extern GT_PTR32(void) r8u_scalar_00573294;
extern GT_PTR32(void) r8u_scalar_005732a0;
extern GT_PTR32(void) r8u_scalar_005732a4;
extern GT_PTR32(void) r8u_scalar_005732b0;
extern GT_PTR32(void) r8u_scalar_005732b4;
extern GT_PTR32(void) r8u_scalar_005732b8;
extern GT_PTR32(void) r8u_scalar_005732dc;
extern GT_PTR32(void) r8u_scalar_005732e0;
extern GT_PTR32(void) r8u_scalar_005732e4;
extern GT_PTR32(void) r8u_scalar_00573318;
extern GT_PTR32(void) r8u_scalar_0057331c;
extern GT_PTR32(void) r8u_scalar_00573320;
extern GT_PTR32(void) r8u_scalar_00573324;

void * r8u_fn_00441270(void)
{
    s32 tmp;

    if ((r8u_scalar_00570f58 == '\0') && (tmp = r8u_call_0036041c(r8u_data_00570f58), tmp != 0)) {
        if ((r8u_scalar_00570f98 == '\0') && (tmp = r8u_call_0036041c(r8u_data_00570f98), tmp != 0)) {
            if ((r8u_scalar_00570fa8 == '\0') && (tmp = r8u_call_0036041c(r8u_data_00570fa8), tmp != 0)) {
                if ((r8u_scalar_00570fc8 == '\0') && (tmp = r8u_call_0036041c(r8u_data_00570fc8), tmp != 0)) {
                    GT_STORE_P(r8u_scalar_005732a4, r8u_data_004d3988);
                    GT_STORE_P(r8u_scalar_005732a0, r8u_data_005732a8);
                    r8u_scalar_0057329c = 0;
                    r8u_call_00360494(r8u_data_00570fc8);
                }
                GT_STORE_P(r8u_scalar_005732b8, r8u_data_0057329c);
                r8u_call_00360494(r8u_data_00570fa8);
            }
            if ((r8u_scalar_00570fa0 == '\0') && (tmp = r8u_call_0036041c(r8u_data_00570fa0), tmp != 0)) {
                GT_STORE_P(r8u_scalar_005732b4, r8u_data_004d3988);
                GT_STORE_P(r8u_scalar_005732b0, r8u_data_005732b8);
                r8u_scalar_005732ac = 0;
                r8u_call_00360494(r8u_data_00570fa0);
            }
            GT_STORE_P(r8u_scalar_005732e4, r8u_data_005732ac);
            r8u_call_00360494(r8u_data_00570f98);
        }
        if ((r8u_scalar_00570f90 == '\0') && (tmp = r8u_call_0036041c(r8u_data_00570f90), tmp != 0)) {
            GT_STORE_P(r8u_scalar_005732e0, r8u_data_004d3994);
            GT_STORE_P(r8u_scalar_005732dc, r8u_data_005732e4);
            r8u_scalar_005732d8 = 0;
            r8u_call_00360494(r8u_data_00570f90);
        }
        GT_STORE_P(r8u_scalar_00573320, r8u_data_005732d8);
        if ((r8u_scalar_00570fc0 == '\0') && (tmp = r8u_call_0036041c(r8u_data_00570fc0), tmp != 0)) {
            GT_STORE_P(r8u_scalar_00573294, r8u_data_004d3988);
            GT_STORE_P(r8u_scalar_00573290, r8u_data_00573298);
            r8u_scalar_0057328c = 0;
            r8u_call_00360494(r8u_data_00570fc0);
        }
        GT_STORE_P(r8u_scalar_00573324, r8u_data_0057328c);
        r8u_call_00360494(r8u_data_00570f58);
    }
    if ((r8u_scalar_00570f50 == '\0') && (tmp = r8u_call_0036041c(r8u_data_00570f50), tmp != 0)) {
        GT_STORE_P(r8u_scalar_0057331c, r8u_data_004d39a0);
        GT_STORE_P(r8u_scalar_00573318, r8u_data_00573320);
        r8u_scalar_00573314 = 0;
        r8u_call_00360494(r8u_data_00570f50);
    }
    return r8u_data_00573314;
}