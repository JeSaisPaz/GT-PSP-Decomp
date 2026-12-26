/* GT PSP EBOOT 0x002cfcb0 - second-level record lookup through the global context table. */
#include "r6_scene.h"

typedef struct R6SceneCtxEntryTable {
    u8 pad_000[0x10];
    u32 count;
    GT_PTR32(u32) entries;
} R6SceneCtxEntryTable;

#if GT_GUEST_LAYOUT
_Static_assert(__builtin_offsetof(R6SceneCtxEntryTable, count) == 0x10, "ctx entry count");
_Static_assert(__builtin_offsetof(R6SceneCtxEntryTable, entries) == 0x14, "ctx entry list");
#endif

extern GT_PTR32(R6SceneCtxEntryTable) r6_scene_ctx_0053c4cc;
extern u8 *r6_scene_fn_002cfa8c(R6SceneCtxEntryTable *table, u32 a, u32 b);

u8 *r6_scene_ctx_pair_lookup(u32 a, u32 b);

u8 *r6_scene_ctx_pair_lookup(u32 a, u32 b)
{
    R6SceneCtxEntryTable *table = GT_LOAD_P(R6SceneCtxEntryTable, r6_scene_ctx_0053c4cc);

    if (table == 0)
        return 0;
    return r6_scene_fn_002cfa8c(table, a, b);
}
