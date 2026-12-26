/* GT PSP EBOOT 0x0031b4dc - return the pointer at +0. */
#include "r6_scene.h"

const void *r6_scene_get_00(R6SceneThreePtr *self)
{
    return GT_LOAD_P(const void, self->ptr);
}
