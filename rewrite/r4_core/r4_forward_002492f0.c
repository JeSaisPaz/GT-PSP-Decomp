/* GT PSP EBOOT 0x002492f0 - tail call 0x0024c8e0 with the member at +120. */
#include "r4_core.h"

u32 r4_tgt_0024c8e0(void *a0, u32 a1, u32 a2, u32 a3);

u32 r4_forward_002492f0(void *self, u32 a1, u32 a2, u32 a3)
{
    const R4CoreForward120 *view = self;
    return r4_tgt_0024c8e0(GT_LOAD_P(void, view->member), a1, a2, a3);
}
