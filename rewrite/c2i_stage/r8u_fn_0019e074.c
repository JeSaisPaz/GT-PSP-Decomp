/* GT PSP EBOOT 0x0019e074 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001d2684(void * p0);
extern void r8u_call_001d36a8(void * p0);
extern void r8u_call_003f1120(void * p0, void * p1, void * p2);
extern u32 r8u_call_003f1450(void * p0, u32 p1, u32 p2);
extern u8 r8u_data_004ca6e0[];

void r8u_fn_0019e074(R8uV0019e074_0 * self, s32 value2, u32 value3)
{
  (void) value3;
    R8uV0019e074_2 item; /* sp+0 */

    if ((value2 < 0) || ((s32)r8u_vcfn_0019e074_1(GT_LOAD_P(void, GT_LOAD_P(R8uV0019e074_1, self->f_0)->f_1c8), self) <= value2)) {
        R8uV0019e074_2 *end;

        r8u_call_001d36a8(&item);
        end = GT_LOAD_P(void, self->f_ac);
        GT_STORE_P(item.f_0, r8u_data_004ca6e0);
        item.f_20 = 0;
        item.f_24 = 0;
        if (end == GT_LOAD_P(void, self->f_b0)) {
            r8u_call_003f1120((void *)(((s32 *)self) + 0x2a), end, &item);
        } else {
            if (end != 0) {
                *end = item;
                end = GT_LOAD_P(void, self->f_ac);
            }
            GT_STORE_P(self->f_ac, end + 1);
        }
        GT_STORE_P(item.f_0, r8u_data_004ca6e0);
        r8u_call_001d2684(&item);
    } else {
        u32 at = self->f_a8 + value2 * 0x28;

        r8u_call_003f1450((void *)(((s32 *)self) + 0x2a), at + 0x28, at);
    }
}
