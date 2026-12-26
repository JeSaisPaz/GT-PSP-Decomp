/* GT PSP EBOOT 0x003089ac - forward three arguments and two zeros to 0x3088d8. */
#include "r6_scene.h"

u32 r6_scene_tail_003088d8(void *a, void *b, void *c)
{
    return r6_scene_fn_003088d8(a, b, c, 0u, 0u);
}
