/* GT PSP EBOOT 0x002f0130 - fill out from the holder member virtual slot 0x14, or zero it. */
#include "r6_scene.h"

R6SceneThreeWordResult * r6_scene_virtual14_into(R6SceneThreeWordResult *out, R6ScenePairHolder *holder, u32 value3, u32 value4, u32 value5, float fvalue6)
{
    R6ScenePairItem *item = GT_LOAD_P(R6ScenePairItem, holder->field_04);

    if (item == 0)
        item = GT_LOAD_P(R6ScenePairItem, holder->field_08);
    if (item == 0) {
        out->word_00 = 0;
        out->word_04 = 0;
        out->word_08 = 0;
    } else {
        GT_LOAD_FN(GtFn_R6SceneVtblCall14_slot_14, GT_LOAD_P(const R6SceneVtblCall14, item->vtbl)->slot_14)(out, item, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), fvalue6);
        __asm__ volatile("" ::: "memory");
    }
    return out;
}
