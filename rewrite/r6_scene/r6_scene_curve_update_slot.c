/* GT PSP EBOOT 0x002d3eb0 - set a curve slot's sine-shaped interpolation weight. */
#include "r6_scene.h"

static float curve_finish(float angle, s16 gain, float scale);

void r6_scene_curve_update_slot(R6SceneCurveTable *self, u32 index, s32 value)
{
    s32 other_sel = (s32)self->slot[(s32) (1u - index)].field_05;
    R6SceneScaleEntry *other = GT_LOAD_P(R6SceneScaleEntry, self->entries) + other_sel;
    R6SceneScaleEntry *cur = GT_LOAD_P(R6SceneScaleEntry, self->entries) + (s32)self->slot[index].field_05;
    float angle = 1.5707964f;

    if (other_sel >= 0) {
        if (value < (s32)cur->field_02) {
            float ratio = (float)(value - (s32)other->field_04) /
                          (float)((s32)cur->field_02 - (s32)other->field_04);
            if (!(ratio > 0.0f)) {
                self->slot[index].field_0c = 0.0f;
                return;
            }
            angle = ratio * 1.5707964f;
        } else if ((s32)cur->field_04 < value) {
            s32 edge = (s32)other->field_02;
            float ratio = (float)(edge - value) / (float)(edge - (s32)cur->field_04);
            if (!(ratio > 0.0f)) {
                self->slot[index].field_0c = 0.0f;
                return;
            }
            angle = ratio * 1.5707964f;
        }
    }
    self->slot[index].field_0c = curve_finish(angle, cur->field_06, self->field_3c);
}

static float curve_finish(float angle, s16 gain, float scale)
{
    float t = angle * angle;
    float gain_scale = (float)gain * 6.1035156e-05f * scale;
    float value = angle *
        (t * (t * (t * (t * 2.6018993e-06f - 0.00019807417f) + 0.0083330255f) - 0.16666657f) + 1.0f) *
        gain_scale;
    return value < 0.0f ? -value : value;
}
