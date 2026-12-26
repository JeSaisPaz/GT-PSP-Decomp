/* GT PSP EBOOT 0x00308efc - return 1 when virtual slot 0x34 is nonzero, else the slot 0x54 answer. */
#include "r6_scene.h"

u32 r6_scene_try_virtuals_34_54(R6SceneGlobalItem *self, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6)
{
    u32 result = 1;
    if (GT_LOAD_FN(GtFn_R6SceneGlobalVtbl_slot_34, GT_LOAD_P(const R6SceneGlobalVtbl, self->vtbl)->slot_34)(self, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), fvalue6) == 0) {
        result = GT_LOAD_FN(GtFn_R6SceneGlobalVtbl_slot_54, GT_LOAD_P(const R6SceneGlobalVtbl, self->vtbl)->slot_54)(self, 0, 0, 0, 0.0f, 0, 0);
        __asm__ volatile("" ::: "memory");
    }
    return result;
}
