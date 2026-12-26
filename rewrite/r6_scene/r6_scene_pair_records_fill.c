/* GT PSP EBOOT 0x002d4294 - call slot 0x28 twice and tag the two records with 0xff. */
#include "r6_scene.h"

void r6_scene_pair_records_fill(R6ScenePairRecordObj *self)
{
    u32 i;

    for (i = 0; i < 2; i++) {
        GT_LOAD_FN(GtFn_R6SceneVtbl2_slot_28, GT_LOAD_P(const R6SceneVtbl2, self->vtbl)->slot_28)(self, i);
        if (i == 0)
            self->record0_tag = 0xff;
        else
            self->record1_tag = 0xff;
    }
}
