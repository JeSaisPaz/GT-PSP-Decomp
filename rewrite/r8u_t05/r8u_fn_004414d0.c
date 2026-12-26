/* GT PSP EBOOT 0x004414d0 - translated from EBOOT decompilation */
#include "r8u_t05.h"

extern u32 r8u_call_0036041c(void * p0);
extern void r8u_call_00360494(void * p0);
extern u32 r8u_scalar_0057329c;
extern u32 r8u_scalar_005732ac;
extern u32 r8u_scalar_005732d8;
extern u32 r8u_scalar_00573300;
extern u8 r8u_data_004d3988[];
extern u8 r8u_data_004d3994[];
extern u8 r8u_data_004d399c[];
extern u8 r8u_data_00570f70[];
extern u8 r8u_data_00570f78[];
extern u8 r8u_data_00570f90[];
extern u8 r8u_data_00570f98[];
extern u8 r8u_data_00570fa0[];
extern u8 r8u_data_00570fa8[];
extern u8 r8u_data_00570fc8[];
extern u8 r8u_data_0057329c[];
extern u8 r8u_data_005732a8[];
extern u8 r8u_data_005732ac[];
extern u8 r8u_data_005732b8[];
extern u8 r8u_data_005732d8[];
extern u8 r8u_data_005732e4[];
extern u8 r8u_data_00573300[];
extern u8 r8u_data_0057330c[];
extern u8 r8u_scalar_00570f70;
extern u8 r8u_scalar_00570f78;
extern u8 r8u_scalar_00570f90;
extern u8 r8u_scalar_00570f98;
extern u8 r8u_scalar_00570fa0;
extern u8 r8u_scalar_00570fa8;
extern u8 r8u_scalar_00570fc8;
extern GT_PTR32(void) r8u_scalar_005732a0;
extern GT_PTR32(void) r8u_scalar_005732a4;
extern GT_PTR32(void) r8u_scalar_005732b0;
extern GT_PTR32(void) r8u_scalar_005732b4;
extern GT_PTR32(void) r8u_scalar_005732b8;
extern GT_PTR32(void) r8u_scalar_005732dc;
extern GT_PTR32(void) r8u_scalar_005732e0;
extern GT_PTR32(void) r8u_scalar_005732e4;
extern GT_PTR32(void) r8u_scalar_00573304;
extern GT_PTR32(void) r8u_scalar_00573308;
extern GT_PTR32(void) r8u_scalar_0057330c;

void * r8u_fn_004414d0(void)
{
    s32 tmp;

    if ((r8u_scalar_00570f78 == '\0') && (tmp = r8u_call_0036041c(r8u_data_00570f78), tmp != 0)) {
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
        GT_STORE_P(r8u_scalar_0057330c, r8u_data_005732d8);
        r8u_call_00360494(r8u_data_00570f78);
    }
    if ((r8u_scalar_00570f70 == '\0') && (tmp = r8u_call_0036041c(r8u_data_00570f70), tmp != 0)) {
        GT_STORE_P(r8u_scalar_00573308, r8u_data_004d399c);
        GT_STORE_P(r8u_scalar_00573304, r8u_data_0057330c);
        r8u_scalar_00573300 = 0;
        r8u_call_00360494(r8u_data_00570f70);
    }
    return r8u_data_00573300;
}