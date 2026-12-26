/* GT PSP EBOOT 0x00314dc4 - append a node to the list embedded at +0xc. */
#include "r6_scene.h"

void r6_scene_list_append(R6SceneListOwner *self, R6SceneLinkNode4 *node)
{
    R6SceneListNodeList *list = &self->list;
    R6SceneLinkNode4 *tail = GT_LOAD_P(R6SceneLinkNode4, list->tail);

    GT_STORE_P(list->tail , node);
    if (tail == 0)
        GT_STORE_P(list->head , node);
    else
        GT_STORE_P(tail->next , node);
    if (node != 0)
        GT_STORE_P(node->next , 0);
    list->count++;
}
