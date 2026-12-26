/* GT PSP EBOOT 0x003ea8b8 - r8_map_find_003ea8b8 */
#include "r8_map_find.h"

R8MfNode *r8_map_find_003ea8b8(R8MfTree *tree, const R8MfKeyBox *key_box)
{
    R8MfNode *end_node = (R8MfNode *)((u8 *)tree + 4u);
    R8MfNode *node = GT_LOAD_P(R8MfNode, tree->root);
    R8MfNode *bound = end_node;
    if (node != 0) {
        u8 *key = GT_LOAD_P(u8, key_box->chars);
        do {
            u8 *node_key = GT_LOAD_P(u8, node->key);
            u32 node_length = ((const R8MfU32 *)(node_key - 12))->value;
            u32 key_length = ((const R8MfU32 *)(key - 12))->value;
            u32 common = key_length < node_length ? key_length : node_length;
            u32 order = node_length - key_length;
            u32 compared = (u32)r8_mf_memcmp_00332170(node_key, key, common);
            if (compared != 0u)
                order = compared;
            if ((s32)order < 0) {
                node = GT_LOAD_P(struct R8MfNode, node->right);
            } else {
                bound = node;
                node = GT_LOAD_P(struct R8MfNode, node->left);
            }
        } while (node != 0);
    }
    if (bound != end_node) {
        u8 *key = GT_LOAD_P(u8, key_box->chars);
        u32 key_length = ((const R8MfU32 *)(key - 12))->value;
        u8 *bound_key = GT_LOAD_P(u8, bound->key);
        u32 bound_length = ((const R8MfU32 *)(bound_key - 12))->value;
        u32 common = bound_length < key_length ? bound_length : key_length;
        u32 order = key_length - bound_length;
        u32 compared = (u32)r8_mf_memcmp_00332170(key, bound_key, common);
        if (compared != 0u)
            order = compared;
        if ((s32)order < 0)
            bound = end_node;
    }
    return bound;
}
