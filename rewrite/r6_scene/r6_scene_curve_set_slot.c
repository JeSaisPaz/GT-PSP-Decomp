/* GT PSP EBOOT 0x002d3e28 - set a curve slot's cached float from its selected entry. */
#include "r6_scene.h"

void r6_scene_curve_set_slot(R6SceneCurveTable *self, u32 index, s32 value)
{
    R6SceneScaleEntry *entry = GT_LOAD_P(R6SceneScaleEntry, self->entries) + (s32)self->slot[index].field_05;
    float scale = (float)entry->field_08 * 0.00024414062f;

    if (((s8) self->field_44) == 0) {
        self->slot[index].field_08 = scale * ((float)value / (float)entry->field_00);
        return;
    }
    self->slot[index].field_08 = scale;
}
