/* GT PSP EBOOT 0x00197690 - read half 122. */
#include "c2r3_hb210.h"
u32 r3h210_00197690_read_half_122(R3Hb210HalfOwner *self, R3Hb210ExtractVisitor *stream, float fvalue3)
{
  (void) fvalue3;
    u32 raw = r3_hb210_extract_value(stream, &r3_hb210_prop_vtable_004c9978);
    s32 value = (s32)(s16)(u16)raw;
    self->half_122 = (u16)value;
    return (u32)value;
}
