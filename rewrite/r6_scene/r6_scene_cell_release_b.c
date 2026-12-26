/* GT PSP EBOOT 0x00306400 - clear the 0x5433bc global when it is self, then release the member via slot 0. */
#include "r6_scene.h"

void r6_scene_cell_release_b(R6SceneCellOwner *self)
{
    R6SceneCellOwner *current = GT_LOAD_P(R6SceneCellOwner, r6_scene_global_005433bc);

    if (current == self)
        current = 0;
    GT_STORE_P(r6_scene_global_005433bc , current);
    if (GT_LOAD_P(struct R6SceneReleaseMember, self->member) != 0) {
        GT_LOAD_FN(GtFn_R6SceneReleaseMemberVtbl_destroy, GT_LOAD_P(const R6SceneReleaseMemberVtbl, GT_LOAD_P(struct R6SceneReleaseMember, self->member)->vtbl)->destroy)(GT_LOAD_P(struct R6SceneReleaseMember, self->member), self->field_00);
        self->field_00 = 0;
        GT_STORE_P(self->member , 0);
    }
}
