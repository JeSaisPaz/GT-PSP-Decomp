/* GT PSP EBOOT 0x002ee570 - call virtual slot 8 of every item in the pointer array with arg. */
#include "r6_scene.h"

void r6_scene_item2_list_call08(R6SceneItem2List *self, u32 arg)
{
    GT_PTR32(R6SceneItem2) *p = GT_LOAD_P(GT_PTR32(R6SceneItem2), self->begin);
    GT_PTR32(R6SceneItem2) *end = GT_LOAD_P(GT_PTR32(R6SceneItem2), self->end);

    while (p != end) {
        R6SceneItem2 *item = GT_LOAD_P(R6SceneItem2, *p);
        GT_LOAD_FN(GtFn_R6SceneVtbl2_slot_08, GT_LOAD_P(const R6SceneVtbl2, item->vtbl)->slot_08)(item, arg);
        p++;
    }
}
