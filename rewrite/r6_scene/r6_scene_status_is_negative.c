/* GT PSP EBOOT 0x002f3fec - sign bit of the signed halfword at +0x0e. */
#include "r6_scene.h"

u32 r6_scene_status_is_negative(const R6SceneStatusHalf *self)
{
    return ((u32)(s32)self->field_0e) >> 31;
}
