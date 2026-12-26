/* GT PSP EBOOT 0x002d04b4 - refresh cached selector state from the selected entry. */
#include "r6_scene.h"

void r6_scene_dyn_select_refresh(R6SceneDynCache *self)
{
    u32 base = (u32)self->field_85 * 4u + 3u;
    s32 raw_speed = (s32)self->sel_data[base + 1u];
    float speed = (float)raw_speed;
    u32 limit_bits = self->sel_data[base + 3u];
    float limit;
    __builtin_memcpy(&limit, &limit_bits, sizeof limit);

    if (self->field_dc == speed && self->field_e0 == limit &&
        self->field_e4 == self->sel_data[base] && self->field_e5 == self->field_84)
        return;
    self->field_dc = speed;
    self->field_e0 = limit;
    GT_STORE_P(self->refresh , (const void *)r6_scene_fn_002d079c);
    self->field_e4 = (u8)self->sel_data[base];
    self->field_e5 = self->field_84;
}
