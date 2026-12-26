/* GT PSP EBOOT 0x0016201c - update the low nibble of flags +0xE0 from the on byte. */
#include "r3_leaves.h"

void leaf_0016201c_flags_low_set(R3SceneNode *self, u32 on)
{
    u32 flags = self->flags_e0;
    u32 on_byte = on & 0xFFu;
    u32 low = (on_byte != 0u ? 2u : 0u) | (flags & 13u);
    self->flags_e0 = (flags & ~0xFu) | low;
}
