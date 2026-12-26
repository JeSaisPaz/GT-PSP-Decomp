/* GT PSP EBOOT 0x0017A39C - whether self+0x20C * 0.9 is below self+0x208. */
#include "r3_misc.h"

u32 misc_0017a39c_scaled_20c_below_208(const R3MiscTipState *self)
{
    float a = r3m_mul(self->value_20C, r3m_bitsf(0x3F666666u));
    return a < self->limit_208 ? 1u : 0u;
}
