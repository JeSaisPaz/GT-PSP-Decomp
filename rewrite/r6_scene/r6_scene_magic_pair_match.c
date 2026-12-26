/* GT PSP EBOOT 0x002f2ce8 - test both supported magic words. */
#include "r6_scene.h"

u32 r6_scene_magic_pair_match(const u32 *word)
{
    return *word == 0x54585333u || *word == 0x74585333u;
}
