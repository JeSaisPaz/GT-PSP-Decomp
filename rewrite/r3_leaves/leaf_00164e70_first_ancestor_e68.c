/* GT PSP EBOOT 0x00164e70 - first ancestor via 0x00164E68 without flag bit 12 of +0xE0. */
#include "r3_leaves.h"

R3SceneNode *leaf_00164e70_first_ancestor_e68(R3SceneNode *self)
{
    R3SceneNode *object = r3_fn_00164e68(self);
    while (object != 0 && (object->flags_e0 & 0x1000u) != 0u)
        object = r3_fn_00164e68(object);
    return object;
}
