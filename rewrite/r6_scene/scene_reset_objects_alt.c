/* GT PSP EBOOT 0x002cc7ec - reset the scene object's linked sub-objects (alias pair). */
#include "r6_scene.h"

void scene_reset_objects_alt(R6SceneObj *self)
{
    r6_scene_sub_reset_00308c04(self->sub_248);
    self->field_360 = 0;
    self->field_364 = 0;
    r6_scene_sub_fini_003165b4(self->sub_368);
}
