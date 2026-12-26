/* GT PSP EBOOT 0x002cdce0 - return 1 when the inner object at +0x1c answers nonzero to slot 0x24. */
#include "r6_scene.h"

u32 r6_scene_inner_virtual24(R6SceneInnerHolder *self)
{
    R6SceneGlobalItem *inner = GT_LOAD_P(R6SceneGlobalItem, self->inner);

    if (inner != 0 && GT_LOAD_FN(GtFn_R6SceneGlobalVtbl_slot_24, GT_LOAD_P(const R6SceneGlobalVtbl, inner->vtbl)->slot_24)(inner) != 0)
        return 1;
    return 0;
}
