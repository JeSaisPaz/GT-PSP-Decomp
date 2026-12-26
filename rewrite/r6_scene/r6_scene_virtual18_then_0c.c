/* GT PSP EBOOT 0x0030c5d0 - call virtual slot 0x18 then slot 0x0c on the object. */
#include "r6_scene.h"

void r6_scene_virtual18_then_0c(R6SceneGlobalItem *self)
{
    GT_LOAD_FN(GtFn_R6SceneGlobalVtbl_slot_18, GT_LOAD_P(const R6SceneGlobalVtbl, self->vtbl)->slot_18)(self);
    GT_LOAD_FN(GtFn_R6SceneGlobalVtbl_slot_0c, GT_LOAD_P(const R6SceneGlobalVtbl, self->vtbl)->slot_0c)(self);
}
