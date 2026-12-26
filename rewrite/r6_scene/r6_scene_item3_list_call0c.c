/* GT PSP EBOOT 0x002ee5d0 - call virtual slot 0x0c of every item with two arguments. */
#include "r6_scene.h"

void r6_scene_item3_list_call0c(R6SceneItem3List *self, u32 a, u32 b)
{
    GT_PTR32(R6SceneItem3) *p = GT_LOAD_P(GT_PTR32(R6SceneItem3), self->begin);
    GT_PTR32(R6SceneItem3) *end = GT_LOAD_P(GT_PTR32(R6SceneItem3), self->end);

    while (p != end) {
        R6SceneItem3 *item = GT_LOAD_P(R6SceneItem3, *p);
        GT_LOAD_FN(GtFn_R6SceneVtbl3_slot_0c, GT_LOAD_P(const R6SceneVtbl3, item->vtbl)->slot_0c)(item, a, b);
        p++;
    }
}
