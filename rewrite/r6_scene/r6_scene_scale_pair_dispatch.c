/* GT PSP EBOOT 0x002f8f50 - scale the two pair fields, store them, then tail-call slot 0x34. */
#include "r6_scene.h"

void r6_scene_scale_pair_dispatch(float y_scale, float x_scale, R6SceneScalePair *self)
{
    R6SceneScaleTarget *target = GT_LOAD_P(R6SceneScaleTarget, self->object);
    s32 x;
    s32 y;

    if (target == 0)
        return;
    y = (s32)((float)self->field_14 * y_scale);
    x = (s32)((float)self->field_18 * x_scale);
    target->field_08 = (u32)x;
    target->field_04 = (u32)y;
    GT_LOAD_FN(GtFn_R6SceneScaleVtblSlot34_slot_34, GT_LOAD_P(const R6SceneScaleVtblSlot34, target->vtbl)->slot_34)(target, 0u, 0u, (u32)y, (u32)x, y_scale, x_scale, 0.0f, 0.0f);
}
