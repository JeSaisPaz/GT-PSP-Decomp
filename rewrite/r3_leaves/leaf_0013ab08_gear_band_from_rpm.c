/* GT PSP EBOOT 0x0013ab08 - classify the u16 at +0x36 into band 1/2/3 and store at +0x12. */
#include "r3_leaves.h"

u32 leaf_0013ab08_gear_band_from_rpm(R3GearProfile *self)
{
    u16 value = self->limit_36;
    u32 band = value < 4500u ? 1u : (value < 5000u ? 2u : 3u);
    self->kind_12 = (u8)band;
    return band;
}
