/* GT PSP EBOOT 0x00304998 - return self+0x44 when the low byte of flag is set. */
#include "r6_scene.h"

u8 *r6_scene_sub_or_null(R6SceneObj *self, u32 flag)
{
    if ((u8)flag == 0)
        return 0;
    return (u8 *)self + 0x44;
}
