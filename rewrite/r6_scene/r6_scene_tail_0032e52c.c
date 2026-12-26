/* GT PSP EBOOT 0x002cc830 - forward the 0x565170 data address to 0x32e52c. */
#include "r6_scene.h"

void r6_scene_tail_0032e52c(void)
{
    r6_scene_fn_0032e52c(r6_scene_data_00565170);
}
