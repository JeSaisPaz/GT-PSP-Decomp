/* GT PSP EBOOT 0x001dc5c8 - format a text value into a bitfield on self. */
#include "r4_ui.h"

void r4_tgt_0031c920(void *slot, const void *table, void *a2, void *a3);
u32 r4_tgt_0031ca54(void *slot, u32 text, u32 zero, void *a3);

u32 r4_set_field_from_text_001dc5c8(void *self, void *text_ptr, void *a2, void *a3)
{
    u32 tmp[2] = { 0u };
    const R4UiWord0 *text = text_ptr;
    (void)r4_tgt_0031c920(tmp, r4_data_0048942c, a2, a3);
    u32 value = r4_tgt_0031ca54(tmp, text->f_00, 0u, a3);
    R4UiFlags1b0 *obj = self;
    u32 flags = obj->flags;
    u32 bits = (flags & ~(0x00000001u << 7)) | ((value & 0x00000001u) << 7);
    obj->flags = bits;
  return value;
}
