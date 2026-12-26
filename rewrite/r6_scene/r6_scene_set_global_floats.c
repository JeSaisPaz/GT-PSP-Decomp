/* GT PSP EBOOT 0x002f3df4 - write the three global floats at 0x00543204..0c. */
#include "r6_scene.h"

void r6_scene_set_global_floats(float x, float y, float z)
{
    r6_scene_global_00543204 = x;
    r6_scene_global_00543208 = y;
    r6_scene_global_0054320c = z;
}
