/* GT PSP EBOOT 0x00305790 - forward the 0x5433e8 data address to 0x33057c. */
#include "r6_scene.h"

u32 r6_scene_tail_0033057c(void)
{
    return r6_scene_fn_0033057c(r6_scene_data_005433e8);
}
