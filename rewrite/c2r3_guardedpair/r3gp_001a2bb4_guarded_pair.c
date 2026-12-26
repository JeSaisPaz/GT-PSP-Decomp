/* GT PSP EBOOT 0x001a2bb4 - prepare via helper, validate object, assign on success. */
#include "c2r3_guardedpair.h"
u32 r3gp_001a2bb4_guarded_pair(R3PairWord *self, const R3PairWord *source)
{
    void *object = GT_LOAD_P(void, source->object_00);
    if (object == 0)
        return 0u;
    void *prepared = pair_prepare_001a292c(self, source);
    if (pair_matches_00272f20(object, prepared) == 0u)
        return 0u;
    holder_assign_00257ad8(self, GT_LOAD_P(void, source->object_00));
    return 1u;
}
