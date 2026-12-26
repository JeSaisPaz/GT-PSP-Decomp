/* GT PSP EBOOT 0x002f6c58 - clear +4/+8 and call virtual slot 0x34 with three zero arguments. */
#include "r6_scene.h"

u32 r6_scene_clear_pair_call_34(R6SceneVtbl4Obj *self, float fvalue2)
{
    self->field_04 = 0;
    self->field_08 = 0;
    return GT_LOAD_FN(GtFn_R6SceneVtbl4_slot_34, GT_LOAD_P(const R6SceneVtbl4, self->vtbl)->slot_34)(self, 0u, 0u, 0u, 0, fvalue2);
}
