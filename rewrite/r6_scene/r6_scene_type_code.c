/* GT PSP EBOOT 0x0032b774 - map a supported type id to itself. */
#include "r6_scene.h"

u32 r6_scene_type_code(u32 unused, u32 type)
{
    (void)unused;
    if (type >= 1u && type <= 13u)
        return type;
    return 0;
}
