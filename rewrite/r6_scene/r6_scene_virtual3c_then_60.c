/* GT PSP EBOOT 0x0030901c - return slot 0x3c answer when nonzero, else tail-call slot 0x60. */
#include "r6_scene.h"

u32 r6_scene_virtual3c_then_60(R6SceneGlobalItem *self, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
    u32 result = GT_LOAD_FN(GtFn_R6SceneGlobalVtbl_slot_3c, GT_LOAD_P(const R6SceneGlobalVtbl, self->vtbl)->slot_3c)(self, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), value4, value5, value6, fvalue7, fvalue8, fvalue9, fvalue10);

    if (result != 0)
        return result;
    return GT_LOAD_FN(GtFn_R6SceneGlobalVtbl_slot_60, GT_LOAD_P(const R6SceneGlobalVtbl, self->vtbl)->slot_60)(self);
}
