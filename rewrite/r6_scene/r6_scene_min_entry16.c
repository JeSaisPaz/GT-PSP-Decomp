/* GT PSP EBOOT 0x002ff124 - return the entry with the smallest +4 float in the count-field table. */
#include "r6_scene.h"

R6SceneEntry16 * r6_scene_min_entry16(R6SceneScanTable16 *self)
{
    R6SceneEntry16 *entry = self->entry;
    R6SceneEntry16 *best = entry;
    u32 count = (self->entry[31].field_0c >> 8) & 0xfu;
    float best_value = best->field_04;

    if (count != 0) {
        u32 i;
        for (i = 0; i < count; i++) {
            if (entry[i].field_04 < best_value)
                best = &entry[i];
            best_value = best->field_04;
        }
    }
    return best;
}
