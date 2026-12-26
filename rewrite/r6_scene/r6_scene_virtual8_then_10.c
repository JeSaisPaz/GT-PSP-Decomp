/* GT PSP EBOOT 0x00309e3c - call virtual slot 8 then slot 0x10 on the object. */
#include "r6_scene.h"

void r6_scene_virtual8_then_10(R6SceneGlobalItem *self)
{
    GT_LOAD_FN(GtFn_R6SceneGlobalVtbl_slot_08, GT_LOAD_P(const R6SceneGlobalVtbl, self->vtbl)->slot_08)(self);
    GT_LOAD_FN(GtFn_R6SceneGlobalVtbl_slot_10, GT_LOAD_P(const R6SceneGlobalVtbl, self->vtbl)->slot_10)(self);
}
