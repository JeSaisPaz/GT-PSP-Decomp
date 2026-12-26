/* GT PSP EBOOT 0x0030c598 - call virtual slot 8 then slot 0x14 on the object. */
#include "r6_scene.h"

void r6_scene_virtual8_then_14(R6SceneGlobalItem *self)
{
    GT_LOAD_FN(GtFn_R6SceneGlobalVtbl_slot_08, GT_LOAD_P(const R6SceneGlobalVtbl, self->vtbl)->slot_08)(self);
    GT_LOAD_FN(GtFn_R6SceneGlobalVtbl_slot_14, GT_LOAD_P(const R6SceneGlobalVtbl, self->vtbl)->slot_14)(self);
}
