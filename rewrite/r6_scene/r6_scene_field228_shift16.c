/* GT PSP EBOOT 0x0030e12c - return the word at +0x228 shifted left by 16. */
#include "r6_scene.h"

int r6_scene_field228_shift16(R6SceneShift228 *self)
{
    return (int)(self->field_228 << 16);
}
