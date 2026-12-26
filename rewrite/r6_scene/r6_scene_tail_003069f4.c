/* GT PSP EBOOT 0x00306a68 - forward the 0x54334c data address to 0x3069f4. */
#include "r6_scene.h"

u32 r6_scene_tail_003069f4(void)
{
    return r6_scene_fn_003069f4(r6_scene_data_0054334c);
}
