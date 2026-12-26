/* GT PSP EBOOT 0x002cfc14 - word at index from the global pointer table, or zero. */
#include "r6_scene.h"

extern GT_PTR32(R6ScenePointerTable) r6_scene_ctx_0053c4cc;
extern u32 r6_scene_fn_002cf9e4(R6ScenePointerTable *table, u32 index);

u32 r6_scene_ctx_word_lookup(u32 index);

u32 r6_scene_ctx_word_lookup(u32 index)
{
    R6ScenePointerTable *table = GT_LOAD_P(R6ScenePointerTable, r6_scene_ctx_0053c4cc);

    if (table == 0)
        return 0;
    return r6_scene_fn_002cf9e4(table, index);
}
