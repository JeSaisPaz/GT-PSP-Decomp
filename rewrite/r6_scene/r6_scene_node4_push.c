/* GT PSP EBOOT 0x00317858 - initialise a node and push it on the 0x5733e0 list. */
#include "r6_scene.h"

void r6_scene_node4_push(R6SceneNode4 *node, u32 a, u32 b)
{
    node->field_00 = a;
    node->field_04 = b;
    GT_STORE_P(node->self , node);
    GT_STORE_P(node->next , (R6SceneNode4 *)GT_LOAD_P(void, r6_scene_global_005733e0));
    GT_STORE_P(r6_scene_global_005733e0 , (void *)&node->next);
}
