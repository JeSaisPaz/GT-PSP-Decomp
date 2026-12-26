/* GT PSP EBOOT 0x003049a8 - store value at +0x40 when the low byte of flag is set. */
#include "r6_scene.h"

void r6_scene_tagged_set40(R6SceneTagged40 *self, u32 value, u32 flag)
{
    if ((u8)flag != 0)
        self->field_40 = value;
}
