/* GT PSP EBOOT 0x0030459c - call slot 0xd4, store (+0x0c,+0x10) arguments, then call slot 0xd8. */
#include "r6_scene.h"

void r6_scene_dispatch_set_0c_10(R6SceneBigDispatchObj *self, u32 a, u32 b)
{
    GT_LOAD_FN(GtFn_R6SceneVtblBig_slot_d4, GT_LOAD_P(const R6SceneVtblBig, self->vtbl)->slot_d4)(self);
    self->field_0c = a;
    self->field_10 = b;
    GT_LOAD_FN(GtFn_R6SceneVtblBig_slot_d8, GT_LOAD_P(const R6SceneVtblBig, self->vtbl)->slot_d8)(self);
}
