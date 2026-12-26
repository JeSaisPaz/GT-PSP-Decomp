/* GT PSP EBOOT 0x00314dfc - append a node to the global list at 0x5648fc. */
#include "r6_scene.h"

void r6_scene_back_list_append(R6SceneLinkNode4 *node)
{
    if (GT_LOAD_P(R6SceneLinkNode4, r6_scene_list_005648fc.tail) == 0) {
        GT_STORE_P(r6_scene_list_005648fc.head , node);
        GT_STORE_P(r6_scene_list_005648fc.tail , node);
    } else {
        GT_STORE_P(GT_LOAD_P(R6SceneLinkNode4, r6_scene_list_005648fc.tail)->next , node);
        GT_STORE_P(r6_scene_list_005648fc.tail , node);
    }
    GT_STORE_P(node->next , 0);
    r6_scene_list_005648fc.count++;
}
