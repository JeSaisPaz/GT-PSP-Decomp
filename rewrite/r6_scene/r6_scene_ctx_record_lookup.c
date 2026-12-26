/* GT PSP EBOOT 0x002cfb5c - record at index of the global context table, or null. */
#include "r6_scene.h"

extern GT_PTR32(R6SceneRecordTable) r6_scene_ctx_0053c4cc;

u8 *r6_scene_ctx_record_lookup(u32 index);

u8 *r6_scene_ctx_record_lookup(u32 index)
{
    R6SceneRecordTable *table = GT_LOAD_P(R6SceneRecordTable, r6_scene_ctx_0053c4cc);

    if (table == 0)
        return 0;
    return r6_scene_record_at(table, index);
}
