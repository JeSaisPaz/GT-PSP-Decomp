/* GT PSP EBOOT 0x002cf54c - forward the 0x53c4ac data address to 0x4160c4. */
#include "r6_scene.h"

u32 r6_scene_tail_004160c4(void)
{
    return r6_scene_fn_004160c4(r6_scene_data_0053c4ac);
}
