/* GT PSP EBOOT 0x002cddb0 - when the +0x5c byte is zero call virtual slot 0x54, then clear +0x44. */
#include "r6_scene.h"

void r6_scene_active_clear(R6SceneStopObj *self, u32 value2, u32 value3, u32 value4, float fvalue5, u32 value6, u32 value7)
{
    if (self->field_5c == 0)
        GT_LOAD_FN(GtFn_R6SceneGlobalVtbl_slot_54, GT_LOAD_P(const R6SceneGlobalVtbl, self->vtbl)->slot_54)(self, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), fvalue5, value6, value7);
    self->field_44 = 0;
}
