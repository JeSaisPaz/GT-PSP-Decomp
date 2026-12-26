/* GT PSP EBOOT 0x00189328 - read word 1e4. */
#include "c2r3_hb210.h"
u32 r3h210_00189328_read_word_1e4(R3Hb210WordOwner1e4 *self, R3Hb210ExtractVisitor *stream, float fvalue3)
{
  (void) fvalue3;
    u32 value = r3_hb210_extract_value(stream, &r3_hb210_prop_vtable_004c9978);
    self->field_1e4 = value;
    return value;
}
