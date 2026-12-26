/* GT PSP EBOOT 0x002f0f24 - set flag byte bit at 0x424 + index. */
#include "r6_scene.h"

void r6_scene_set_bit(R6SceneBits *self, s32 index)
{
    *((u8 *)self + 0x424 + index) = 1;
}
