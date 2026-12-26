/* GT PSP EBOOT 0x002fc764 - forward five arguments with self+0x20 to 0x2fc66c. */
#include "r6_scene.h"

u32 r6_scene_tail_002fc66c(void *a, void *b, void *c)
{
    return r6_scene_fn_002fc66c(a, b, c, a, (u8 *)a + 0x20);
}
