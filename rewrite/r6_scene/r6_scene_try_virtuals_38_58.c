/* GT PSP EBOOT 0x00308f4c - return 1 when virtual slot 0x38 is nonzero, else the slot 0x58 answer. */
#include "r6_scene.h"

u32 r6_scene_try_virtuals_38_58(R6SceneGlobalItem *self, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, u32 value8)
{
    u32 result = 1;
    if (GT_LOAD_FN(GtFn_R6SceneGlobalVtbl_slot_38, GT_LOAD_P(const R6SceneGlobalVtbl, self->vtbl)->slot_38)(self, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), fvalue6, fvalue7, value8) == 0) {
        result = GT_LOAD_FN(GtFn_R6SceneGlobalVtbl_slot_58, GT_LOAD_P(const R6SceneGlobalVtbl, self->vtbl)->slot_58)(self);
        __asm__ volatile("" ::: "memory");
    }
    return result;
}
