/* GT PSP EBOOT 0x002fd51c - call virtual slot 0xc of every item in the +0xa8 array with self. */
#include "r6_scene.h"

void r6_scene_pointer_list_call0c(R6ScenePointerListA8 *self)
{
    GT_PTR32(R6ScenePointerItem) *p = GT_LOAD_P(GT_PTR32(R6ScenePointerItem), self->begin);
    GT_PTR32(R6ScenePointerItem) *end = GT_LOAD_P(GT_PTR32(R6ScenePointerItem), self->end);

    while (p != end) {
        R6ScenePointerItem *item = GT_LOAD_P(R6ScenePointerItem, *p);
        GT_LOAD_FN(GtFn_R6SceneVtblPtr2_slot_0c, GT_LOAD_P(const R6SceneVtblPtr2, item->vtbl)->slot_0c)(item, self);
        p++;
    }
}
