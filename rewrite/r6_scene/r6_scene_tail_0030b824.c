/* GT PSP EBOOT 0x0030b82c - forward the argument and two zeros to 0x30b824. */
#include "r6_scene.h"

u32 r6_scene_tail_0030b824(u32 a)
{
    return r6_scene_fn_0030b824(a, 0u, 0u);
}
