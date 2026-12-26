/* GT PSP EBOOT 0x002d7314 - return the object when its magic word is 0x44584753. */
#include "r6_scene.h"

R6SceneTagObj *r6_scene_tag_check(R6SceneTagObj *self)
{
    if (self == 0 || self->field_00 != 0x44584753u)
        return 0;
    return self;
}
