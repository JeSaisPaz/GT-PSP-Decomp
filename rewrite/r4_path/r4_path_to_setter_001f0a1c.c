/* GT PSP EBOOT 0x001f0a1c - read a path and pass it to 0x001eee30. */
#include "r4_path.h"

u32 r4_tgt_001e8f44(void *holder_slot, void *visitor, u32 *text_slot, u32 a3);
void r4_tgt_001eee30(void *self, void *slot, u32 a2, u32 a3);

void r4_path_to_setter_001f0a1c(void *self, void *visitor, void *a2, void *a3, float fvalue5)
{
  (void) fvalue5;
    u32 holder_slot = 0u;
    u32 text_slot = 0u;
    R4PropDescriptor desc_slot;
    u32 cur_a2, cur_a3;
    (void)a2;
    r4p_visit_string_t(&text_slot, &desc_slot, visitor, a3, 0, &cur_a2, &cur_a3);
    (void)r4_tgt_001e8f44(&holder_slot, visitor, &text_slot, cur_a3);
    (void)r4_tgt_001eee30(self, &holder_slot, cur_a2, cur_a3);
    r4p_release_string(holder_slot, cur_a2, cur_a3);
    r4p_release_string(text_slot, cur_a2, cur_a3);
}
