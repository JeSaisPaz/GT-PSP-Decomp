/* GT PSP EBOOT 0x002cc96c - release the sound global via the 0x32a9f8 cleanup. */
#include "r6_scene.h"

void r6_scene_release_sound_global(void)
{
    r6_scene_fn_0032a9f8();
}
