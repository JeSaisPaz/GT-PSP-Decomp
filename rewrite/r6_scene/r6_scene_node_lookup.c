/* GT PSP EBOOT 0x002fd804 - look up a node by its +2 halfword along the 8-byte chain. */
#include "r6_scene.h"

R6SceneNode8 * r6_scene_node_lookup(R6SceneLookupObj *self, u32 row, s16 key)
{
    s16 index = GT_LOAD_P(R6SceneRowF0, self->rows)[row].field_ec;
    R6SceneNode8 *node;

    if (index < 0)
        return 0;
    node = GT_LOAD_P(R6SceneNode8, self->nodes) + index;
    while (node != 0) {
        s16 next;
        if ((s16)node->field_02 == key)
            return node;
        next = node->field_06;
        if (next < 0)
            return 0;
        node = GT_LOAD_P(R6SceneNode8, self->nodes) + next;
    }
    return 0;
}
