/* GT PSP EBOOT 0x000674fc - SceneTexSet set halfword at +0x330 */
#include "r1b_leaves.h"

SceneTexSetData *scene_texset_set_field_330(SceneTexSet *self, u32 index, u32 value_word)
{
    u16 value = (u16) value_word;
    SceneTexSetData *data = GT_LOAD_P(SceneTexSetData, self->data);
    data->field_330[index] = value;
    return data;
}
