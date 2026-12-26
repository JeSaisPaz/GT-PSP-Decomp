/* GT PSP EBOOT 0x0017F3AC - (self+0xA0 + 21.0) * self+0xC0. */
#include "r3_misc.h"

float misc_0017f3ac_base_plus_21_scaled(const R3MiscTooltipState *self)
{
    return r3m_mul(gt_fpu_add(self->base_A0, 21.0f), self->scale_C0);
}
