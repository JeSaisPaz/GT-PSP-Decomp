/* GT PSP EBOOT 0x0031cbe0 - store three words into the object. */
#include "r6_scene.h"

void r6_scene_set_triple(R6SceneClampObj *self, s32 a, s32 b, s32 c)
{
    self->high = c;
    self->value = a;
    self->low = b;
}
