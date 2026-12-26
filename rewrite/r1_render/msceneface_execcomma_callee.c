/* GT PSP EBOOT 0x00007750 - execute the scene-face command word and return 1. */
#include "r1_render.h"

extern void render_cmd_00065220(void *subobject, u32 value);

u32 msceneface_execcomma_callee(GtRenderSceneObject *self, u32 *value)
{
    render_cmd_00065220(self->subobject_30, *value);
    return 1u;
}
