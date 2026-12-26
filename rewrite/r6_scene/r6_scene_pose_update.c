/* GT PSP EBOOT 0x002f9748 - when flag bit 0 is set, call slot 8 with the pose vectors and store the result at +0xd0. */
#include "r6_scene.h"

void r6_scene_pose_update(R6ScenePoseRecord *self, R6ScenePoseCaller *caller)
{
    R6SceneVec3F local;

    if ((self->field_e2 & 1) == 0)
        return;
    local.field_00 = 0.0f;
    local.field_04 = -1.0f;
    local.field_08 = 0.0f;
    self->field_d0 = GT_LOAD_FN(GtFn_R6ScenePoseVtbl_slot_08, GT_LOAD_P(const R6ScenePoseVtbl, caller->vtbl)->slot_08)(caller, &self->field_b0, &self->field_20, &local, self->field_d0);
}
