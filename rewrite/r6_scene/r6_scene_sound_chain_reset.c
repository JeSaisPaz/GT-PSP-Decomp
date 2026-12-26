/* GT PSP EBOOT 0x002d169c - reset the sound chain with the enabled flag. */
#include "r6_scene.h"

void r6_scene_sound_chain_reset(R6SceneSoundChannel *self)
{
    r6_scene_sound_apply_002d1658(self, 1u);
}
