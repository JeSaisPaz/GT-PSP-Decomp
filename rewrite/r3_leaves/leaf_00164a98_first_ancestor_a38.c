/* GT PSP EBOOT 0x00164a98 - first ancestor via 0x00164A38 without flag bit 12 of +0xE0. */
#include "r3_leaves.h"

R3SceneNode *leaf_00164a98_first_ancestor_a38(R3SceneNode *self)
{
    R3SceneNode *object = r3_fn_00164a38(self);
    while (object != 0 && (object->flags_e0 & 0x1000u) != 0u)
        object = r3_fn_00164a38(object);
    return object;
}
