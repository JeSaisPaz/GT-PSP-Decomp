/* GT PSP EBOOT 0x00305760 - forward the 0x5433e8 data address to 0x3304e0. */
#include "r6_scene.h"

void r6_scene_tail_003304e0(void)
{
    r6_scene_fn_003304e0(r6_scene_data_005433e8);
}
