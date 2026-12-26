/* GT PSP EBOOT 0x002d030c - call virtual slot 0x64 then slot 0x1c on the object. */
#include "r6_scene.h"

u32 r6_scene_virtual64_then_jump1c(R6SceneGlobalItem *self, u32 value2, u32 value3, u32 value4)
{
    GT_LOAD_FN(GtFn_R6SceneGlobalVtbl_slot_64, GT_LOAD_P(const R6SceneGlobalVtbl, self->vtbl)->slot_64)(self, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), value4);
    return GT_LOAD_FN(GtFn_R6SceneGlobalVtbl_slot_1c, GT_LOAD_P(const R6SceneGlobalVtbl, self->vtbl)->slot_1c)(self);
}
