/* GT PSP EBOOT 0x0017F440 - copy renderer +0x34/+0x38 to self +0xAC/+0xB0 and clear bit 13 of +0x58. */
#include "r3_leaves.h"

void leaf_0017f440_copy_renderer_fields(R3RenderBinding *self)
{
    R3Renderer *renderer = GT_LOAD_P(R3Renderer, r3_global_004f28e8);
    u32 flags;
    self->renderer_34 = renderer->value_34;
    self->renderer_38 = renderer->value_38;
    flags = renderer->flags_58 & ~0x2000u;
    renderer->flags_58 = flags;
}
