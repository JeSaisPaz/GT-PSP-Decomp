/* GT PSP EBOOT 0x002ebabc - scaled table value of an entry. */
#include "r6_scene.h"

extern float r6_scene_fn_002eba5c(u32 key);

float r6_scene_entry_value(u32 key);

float r6_scene_entry_value(u32 key)
{
    return r6_scene_fn_002eba5c(key);
}
