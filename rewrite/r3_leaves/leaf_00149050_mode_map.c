/* GT PSP EBOOT 0x00149050 - map mode 2 to 1, mode 3 to 2, else 0 (mode word at +0xDC). */
#include "r3_leaves.h"

u32 leaf_00149050_mode_map(R3RaceGroup *self)
{
    u32 mode = self->mode_DC;
    return mode == 2u ? 1u : (mode == 3u ? 2u : 0u);
}
