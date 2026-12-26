/* GT PSP EBOOT 0x003047c0 - call slot 0xd4, install into the first empty handler slot, then call slot 0xd8. */
#include "r6_scene.h"

void r6_scene_dispatch_add_handler(R6SceneBigDispatchObj *self, void (*fn)(u32 arg), u32 arg)
{
    u32 i;

    GT_LOAD_FN(GtFn_R6SceneVtblBig_slot_d4, GT_LOAD_P(const R6SceneVtblBig, self->vtbl)->slot_d4)(self);
    for (i = 0; i < 16; i++) {
        if (GT_LOAD_FN(GtFn_R6SceneHandlerSlot_fn, self->slot[i].fn) == 0) {
            GT_STORE_P(self->slot[i].fn , fn);
            self->slot[i].arg = arg;
            break;
        }
    }
    GT_LOAD_FN(GtFn_R6SceneVtblBig_slot_d8, GT_LOAD_P(const R6SceneVtblBig, self->vtbl)->slot_d8)(self);
}
