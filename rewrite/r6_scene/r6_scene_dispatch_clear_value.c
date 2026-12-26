/* GT PSP EBOOT 0x00304754 - call slot 0xd4, clear slots whose handler equals value, then call slot 0xd8 with 0x10. */
#include "r6_scene.h"

void r6_scene_dispatch_clear_value(R6SceneDispatchEndObj *self, void (*value)(u32 arg))
{
    u32 i;

    GT_LOAD_FN(GtFn_R6SceneVtblDispatchEnd_slot_d4, GT_LOAD_P(const R6SceneVtblDispatchEnd, self->vtbl)->slot_d4)(self);
    for (i = 0; i < 16; i++) {
        if (GT_LOAD_FN(GtFn_R6SceneHandlerSlot_fn, self->slot[i].fn) == value) {
            GT_STORE_P(self->slot[i].fn , 0);
            self->slot[i].arg = 0;
        }
    }
    GT_LOAD_FN(GtFn_R6SceneVtblDispatchEnd_slot_d8, GT_LOAD_P(const R6SceneVtblDispatchEnd, self->vtbl)->slot_d8)(self, 0x10u);
}
