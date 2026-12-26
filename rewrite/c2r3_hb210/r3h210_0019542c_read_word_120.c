/* GT PSP EBOOT 0x0019542c - read word 120. */
#include "c2r3_hb210.h"
u32 r3h210_0019542c_read_word_120(R3Hb210WordOwner120 *self, R3Hb210ExtractVisitor *stream, float fvalue3)
{
  (void) fvalue3;
    u32 value = r3_hb210_extract_value(stream, &r3_hb210_prop_vtable_004c9978);
    self->field_120 = value;
    return value;
}
