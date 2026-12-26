/* GT PSP EBOOT 0x00330d24 - clear two words. */
#include "r6_scene.h"

void r6_scene_clear_two_words(u32 *out)
{
    out[1] = 0;
    out[0] = 0;
}
