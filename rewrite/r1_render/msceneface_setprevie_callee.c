/* GT PSP EBOOT 0x00007774 - set the scene-face preview word. */
#include "r1_render.h"

extern void render_set_00065244(void *subobject, u32 value);

void msceneface_setprevie_callee(GtRenderSceneObject *self, u32 *value)
{
    render_set_00065244(self->subobject_30, *value);
}
