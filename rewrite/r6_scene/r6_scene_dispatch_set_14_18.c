/* GT PSP EBOOT 0x003045f4 - call slot 0xd4, store (+0x14,+0x18) arguments, then call slot 0xd8. */
#include "r6_scene.h"

void r6_scene_dispatch_set_14_18(R6SceneBigDispatchObj *self, u32 a, u32 b)
{
    GT_LOAD_FN(GtFn_R6SceneVtblBig_slot_d4, GT_LOAD_P(const R6SceneVtblBig, self->vtbl)->slot_d4)(self);
    self->field_14 = a;
    self->field_18 = b;
    GT_LOAD_FN(GtFn_R6SceneVtblBig_slot_d8, GT_LOAD_P(const R6SceneVtblBig, self->vtbl)->slot_d8)(self);
}
