/* GT PSP EBOOT 0x000075e8 - initialise the scene script subobject and store the value at +0x200. */
#include "r1_render.h"

extern void render_init_0006523c(void *subobject, u32 *value);
extern void render_script_000652e8(void *subobject);

void fn_str_scene_script_caller(GtRenderSceneObject *self, u32 value)
{
    render_init_0006523c(self->subobject_30, &self->field_28);
    render_script_000652e8(self->subobject_30);
    self->field_200 = value;
}
