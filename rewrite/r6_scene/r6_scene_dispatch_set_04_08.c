/* GT PSP EBOOT 0x00304544 - call slot 0xd4, store (+0x04,+0x08) arguments, then call slot 0xd8. */
#include "r6_scene.h"

void r6_scene_dispatch_set_04_08(R6SceneBigDispatchObj *self, u32 a, u32 b)
{
    GT_LOAD_FN(GtFn_R6SceneVtblBig_slot_d4, GT_LOAD_P(const R6SceneVtblBig, self->vtbl)->slot_d4)(self);
    self->field_04 = a;
    self->field_08 = b;
    GT_LOAD_FN(GtFn_R6SceneVtblBig_slot_d8, GT_LOAD_P(const R6SceneVtblBig, self->vtbl)->slot_d8)(self);
}
