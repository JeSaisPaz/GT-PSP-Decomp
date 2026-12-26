/* GT PSP EBOOT 0x0031a2a8 - clear the 0x564ae0 global. */
#include "r6_scene.h"

void r6_scene_set_global_00564ae0_zero(void)
{
    r6_scene_global_00564ae0 = 0;
}
