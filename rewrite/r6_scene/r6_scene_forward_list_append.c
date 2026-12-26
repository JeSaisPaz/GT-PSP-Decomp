/* GT PSP EBOOT 0x00314e40 - append a node to the global list at 0x5648ec. */
#include "r6_scene.h"

void r6_scene_forward_list_append(R6SceneForwardNode *node)
{
    if (GT_LOAD_P(R6SceneForwardNode, r6_scene_list_005648ec.tail) == 0) {
        GT_STORE_P(r6_scene_list_005648ec.head , node);
        GT_STORE_P(r6_scene_list_005648ec.tail , node);
    } else {
        GT_STORE_P(GT_LOAD_P(R6SceneForwardNode, r6_scene_list_005648ec.tail)->next , node);
        GT_STORE_P(r6_scene_list_005648ec.tail , node);
    }
    GT_STORE_P(node->next , 0);
    r6_scene_list_005648ec.count++;
}
