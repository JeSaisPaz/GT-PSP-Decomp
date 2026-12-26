/* GT PSP EBOOT 0x001519b8 - store the float value at +0x4FC of the car state at +0x8. */
#include "r3_leaves.h"

void leaf_001519b8_owner_store_4fc(float value, R3LeafOwner *self)
{
    GT_LOAD_P(R3CarPhysics, self->owner)->value_4FC = value;
}
