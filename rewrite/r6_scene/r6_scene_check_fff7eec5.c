/* GT PSP EBOOT 0x00307104 - test the word against 0xfff7eec5. */
#include "r6_scene.h"

u32 r6_scene_check_fff7eec5(const u32 *word)
{
    return *word == 0xfff7eec5u;
}
