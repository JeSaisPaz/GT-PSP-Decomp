/* GT PSP EBOOT 0x00305538 - store the callback context and invoke the callback with self. */
#include "r6_scene.h"

void r6_scene_callback_self_call(R6SceneTailCbObj *self)
{
    if (r6_scene_cb_00543348 == 0)
        return;
    self->field_1c = r6_scene_global_00543344;
    GT_LOAD_FN(R6SceneSelfCb, r6_scene_cb_00543348)(self);
}
