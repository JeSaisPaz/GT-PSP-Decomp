/* GT PSP EBOOT 0x0033a6e8 - test that both +4 and +0xc are nonzero. */
#include "r6_scene.h"

u32 r6_scene_check_parts(R6SceneCheckParts *self)
{
    if (self->field_04 == 0 || self->field_0c == 0)
        return 0;
    return 1;
}
