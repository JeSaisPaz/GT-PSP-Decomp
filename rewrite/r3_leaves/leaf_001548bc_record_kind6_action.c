/* GT PSP EBOOT 0x001548bc - if record+0x52 is 6, set owner+0x778 to 1.0f and clear +0x77C. */
#include "r3_leaves.h"

void leaf_001548bc_record_kind6_action(R3LeafStateSetup *self)
{
    if (GT_LOAD_P(R3CarSpec, self->setup)->kind_52 == 6u) {
        R3CarPhysics *object = GT_LOAD_P(R3CarPhysics, self->owner);
        object->word_778 = 0x3F800000u;
        object->word_77C = 0u;
    }
}
