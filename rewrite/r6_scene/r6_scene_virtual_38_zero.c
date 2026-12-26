/* GT PSP EBOOT 0x002f65c0 - return virtual slot 0x38 with a zero argument. */
#include "r6_scene.h"

u32 r6_scene_virtual_38_zero(R6SceneItem2 *self, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, u32 value8)
{
  (void) value2;
    u32 result = GT_LOAD_FN(GtFn_R6SceneVtbl2_slot_38, GT_LOAD_P(const R6SceneVtbl2, self->vtbl)->slot_38)(self, 0u, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), fvalue6, fvalue7, value8);

    __asm__ volatile("" ::: "memory");
    return result;
}
