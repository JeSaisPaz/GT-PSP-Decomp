/* GT PSP EBOOT 0x002ee500 - call virtual slot 0x10 of every item with two arguments. */
#include "r6_scene.h"

void r6_scene_item3_list_call10(R6SceneItem3List *self, u32 a, u32 b)
{
    GT_PTR32(R6SceneItem3) *p = GT_LOAD_P(GT_PTR32(R6SceneItem3), self->begin);
    GT_PTR32(R6SceneItem3) *end = GT_LOAD_P(GT_PTR32(R6SceneItem3), self->end);

    while (p != end) {
        R6SceneItem3 *item = GT_LOAD_P(R6SceneItem3, *p);
        GT_LOAD_FN(GtFn_R6SceneVtbl3_slot_10, GT_LOAD_P(const R6SceneVtbl3, item->vtbl)->slot_10)(item, a, b);
        p++;
    }
}
