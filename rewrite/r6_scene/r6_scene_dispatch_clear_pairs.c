/* GT PSP EBOOT 0x00304450 - call virtual slot 0xd4, clear the 16 pairs, then call slot 0xd8. */
#include "r6_scene.h"

u32 r6_scene_dispatch_clear_pairs(R6SceneBigDispatchObj *self)
{
    u32 i;

    GT_LOAD_FN(GtFn_R6SceneVtblBig_slot_d4, GT_LOAD_P(const R6SceneVtblBig, self->vtbl)->slot_d4)(self);
    for (i = 0; i < 16; i++) {
        GT_STORE_P(self->slot[i].fn , 0);
        self->slot[i].arg = 0;
    }
    return GT_LOAD_FN(GtFn_R6SceneVtblBig_slot_d8, GT_LOAD_P(const R6SceneVtblBig, self->vtbl)->slot_d8)(self);
}
