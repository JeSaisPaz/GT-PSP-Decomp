/* GT PSP EBOOT 0x00319dec - fill and push a five-word node on the 0x564adc list. */
#include "r6_scene.h"

void r6_scene_node5_push(R6SceneNode5 *node, u32 a, u32 b, u32 c)
{
    node->field_00 = c;
    node->field_04 = b;
    node->field_08 = a;
    node->field_0c = 0;
    node->field_10 = 0;
    GT_STORE_P(node->next , GT_LOAD_P(R6SceneNode5, r6_scene_global_00564adc));
    GT_STORE_P(r6_scene_global_00564adc , node);
}
