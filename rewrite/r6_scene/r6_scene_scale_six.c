/* GT PSP EBOOT 0x002f8fec - store pair fields on the target and dispatch five-argument slot 0x34 twice. */
#include "r6_scene.h"

void r6_scene_scale_six(R6SceneScaleSix *self, float fvalue2, float fvalue3, float fvalue4, float fvalue5)
{
    R6SceneScaleTarget *target = GT_LOAD_P(R6SceneScaleTarget, self->object);

    if (target == 0)
        return;
    target->field_04 = self->field_04;
    target->field_08 = self->field_08;
    GT_LOAD_FN(GtFn_R6SceneScaleVtblSlot34_slot_34, GT_LOAD_P(const R6SceneScaleVtblSlot34, target->vtbl)->slot_34)(target, 0u, 0u, self->field_04, self->field_08, fvalue2, fvalue3, fvalue4, fvalue5);
    target = GT_LOAD_P(R6SceneScaleTarget, self->object);
    GT_LOAD_FN(GtFn_R6SceneScaleVtblSlot34_slot_34, GT_LOAD_P(const R6SceneScaleVtblSlot34, target->vtbl)->slot_34)(target, self->field_0c, self->field_10, self->field_14, self->field_18, 0.0f, 0.0f, 0.0f, 0.0f);
}
