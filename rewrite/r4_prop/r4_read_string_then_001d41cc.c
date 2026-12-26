/* GT PSP EBOOT 0x001d41cc - read a string through the visitor and pass it to apply. */
#include "r4_prop.h"

void r4_tgt_001d3530(void *self, void *slot, u32 a2, u32 a3);

void r4_read_string_then_001d41cc(void *self, void *visitor, void *a2, void *a3, float fvalue5)
{
  (void) fvalue5;
    u32 text_slot;
    R4PropDescriptor desc_slot;
    u32 cur_a2, cur_a3;
    (void)a2;
    r4p_visit_string_t(&text_slot, &desc_slot, visitor, a3, 0, &cur_a2, &cur_a3);
    (void)r4_tgt_001d3530(self, &text_slot, cur_a2, cur_a3);
    r4p_release_string(text_slot, cur_a2, cur_a3);
}
