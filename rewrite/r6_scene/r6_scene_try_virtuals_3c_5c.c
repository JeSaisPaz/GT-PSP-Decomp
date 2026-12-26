/* GT PSP EBOOT 0x00308f9c - return 1 when virtual slot 0x3c is nonzero, else the slot 0x5c answer. */
#include "r6_scene.h"

u32 r6_scene_try_virtuals_3c_5c(R6SceneGlobalItem *self, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7)
{
    u32 result = 1;
    if (GT_LOAD_FN(GtFn_R6SceneGlobalVtbl_slot_3c, GT_LOAD_P(const R6SceneGlobalVtbl, self->vtbl)->slot_3c)(self, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), value4, value5, value6, fvalue7, 0.0f, 0.0f, 0.0f) == 0) {
        result = GT_LOAD_FN(GtFn_R6SceneGlobalVtbl_slot_5c, GT_LOAD_P(const R6SceneGlobalVtbl, self->vtbl)->slot_5c)(self);
        __asm__ volatile("" ::: "memory");
    }
    return result;
}
