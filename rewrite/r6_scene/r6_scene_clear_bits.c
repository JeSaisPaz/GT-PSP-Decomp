/* GT PSP EBOOT 0x002f0e9c - clear the two flag bytes at +0x424/+0x425. */
#include "r6_scene.h"

void r6_scene_clear_bits(R6SceneBits *self)
{
    self->bits[1] = 0;
    self->bits[0] = 0;
}
