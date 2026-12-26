/* GT PSP EBOOT 0x002f2d14 - test the secondary magic word. */
#include "r6_scene.h"

u32 r6_scene_magic_single_match(const u32 *word)
{
    return *word == 0x74585333u;
}
