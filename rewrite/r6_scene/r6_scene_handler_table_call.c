/* GT PSP EBOOT 0x003044f0 - call each non-null handler in the 16-slot table with its argument. */
#include "r6_scene.h"

void r6_scene_handler_table_call(R6SceneBigDispatchObj *self)
{
    u32 i;
    for (i = 0; i < 16; i++) {
        R6SceneHandlerSlot *slot = &self->slot[i];
        if (GT_LOAD_FN(GtFn_R6SceneHandlerSlot_fn, slot->fn) != 0)
            GT_LOAD_FN(GtFn_R6SceneHandlerSlot_fn, slot->fn)(slot->arg);
    }
}
