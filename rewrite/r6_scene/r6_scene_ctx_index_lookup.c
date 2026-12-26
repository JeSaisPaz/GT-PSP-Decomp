/* GT PSP EBOOT 0x002cfc38 - index of the matching entry in the global context list, or -1. */
#include "r6_scene.h"

typedef struct R6SceneCtxList {
    u8 pad_000[0x18];
    u32 count;
    GT_PTR32(GT_PTR32(u8)) entries;
} R6SceneCtxList;

#if GT_GUEST_LAYOUT
_Static_assert(__builtin_offsetof(R6SceneCtxList, count) == 0x18, "ctx list count");
_Static_assert(__builtin_offsetof(R6SceneCtxList, entries) == 0x1c, "ctx list entries");
#endif

extern GT_PTR32(R6SceneCtxList) r6_scene_ctx_0053c4cc;
extern s32 r6_scene_fn_002cfa14(R6SceneCtxList *list, u32 value);

s32 r6_scene_ctx_index_lookup(u32 value);

s32 r6_scene_ctx_index_lookup(u32 value)
{
    R6SceneCtxList *list = GT_LOAD_P(R6SceneCtxList, r6_scene_ctx_0053c4cc);

    if (list == 0)
        return -1;
    return r6_scene_fn_002cfa14(list, value);
}
