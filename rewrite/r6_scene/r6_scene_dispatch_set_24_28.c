/* GT PSP EBOOT 0x003046a4 - call slot 0xd4, store (+0x24,+0x28) arguments, then call slot 0xd8. */
#include "r6_scene.h"

u32 r6_scene_dispatch_set_24_28(R6SceneBigDispatchObj *self, u32 a, u32 b)
{
    GT_LOAD_FN(GtFn_R6SceneVtblBig_slot_d4, GT_LOAD_P(const R6SceneVtblBig, self->vtbl)->slot_d4)(self);
    self->field_24 = a;
    self->field_28 = b;
    return GT_LOAD_FN(GtFn_R6SceneVtblBig_slot_d8, GT_LOAD_P(const R6SceneVtblBig, self->vtbl)->slot_d8)(self);
}
