/* GT PSP EBOOT 0x002f4174 - call each non-null handler for the selected entry with its value and argument. */
#include "r6_scene.h"

void r6_scene_call_handlers(R6SceneHandlerSource *source, R6SceneCallTargets *targets, u32 argument)
{
    s32 i;
    for (i = 0; i < source->count; i++) {
        const R6SceneCallEntry *entry = &GT_LOAD_P(R6SceneCallEntry, source->entries)[i];
        u32 handler = GT_LOAD_P(u32, targets->handlers)[i];
        if (handler != 0)
            GT_LOAD_FN(GtFn_R6SceneCallTargets_handlers, handler)(&GT_LOAD_P(u32, targets->values)[entry->field_06], argument);
    }
}
