/* GT PSP EBOOT 0x002e47c4 - return 1 when any of four stride-0xc halfwords at +0x20 is nonzero. */
#include "r6_scene.h"

u32 r6_scene_scan_four_halves(R6SceneScanObj *self)
{
    u32 i;

    for (i = 0; i < 4; i++) {
        if (self->entry[i].field_00 != 0)
            return 1;
    }
    return 0;
}
