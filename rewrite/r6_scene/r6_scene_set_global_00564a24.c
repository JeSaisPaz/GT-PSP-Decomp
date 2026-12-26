/* GT PSP EBOOT 0x003168d4 - set the 0x564a24 global to one. */
#include "r6_scene.h"

void r6_scene_set_global_00564a24(void)
{
    r6_scene_global_00564a24 = 1;
}
