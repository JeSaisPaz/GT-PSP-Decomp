/* GT PSP EBOOT 0x0000772c - load the scene-face command word and return 1. */
#include "r1_render.h"

extern void render_load_00065230(void *subobject, u32 value);

u32 msceneface_loadcomma_callee(GtRenderSceneObject *self, u32 *value)
{
    render_load_00065230(self->subobject_30, *value);
    return 1u;
}
