/* GT PSP EBOOT 0x002cd518 - swap the two arguments and forward to 0x346ce0. */
#include "r6_scene.h"

void r6_scene_tail_00346ce0(u32 a, u32 b, void *object3)
{
    r6_scene_fn_00346ce0(b, a, object3);
}
