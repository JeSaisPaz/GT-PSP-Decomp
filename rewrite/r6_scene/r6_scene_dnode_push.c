/* GT PSP EBOOT 0x003168e4 - push a node with two words on the 0x5733dc list. */
#include "r6_scene.h"

void r6_scene_dnode_push(R6SceneDNode *node, u32 a, u32 b)
{
    GT_STORE_P(node->self , node);
    GT_STORE_P(node->next , GT_LOAD_P(R6SceneDNode, r6_scene_global_005733dc));
    GT_STORE_P(r6_scene_global_005733dc , node);
    node->field_0c = b;
    node->field_08 = a;
}
