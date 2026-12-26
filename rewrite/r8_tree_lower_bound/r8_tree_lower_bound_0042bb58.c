/* GT PSP EBOOT 0x0042bb58 - r8_tree_lower_bound_0042bb58 */
#include "r8_tree_lower_bound.h"

R8TlbNode *r8_tree_lower_bound_0042bb58(R8TlbTree *tree, const R8TlbKeyBox *key_box)
{
    R8TlbNode *best = (R8TlbNode *)((u8 *)tree + 4u);
    R8TlbNode *node = GT_LOAD_P(R8TlbNode, tree->root);
    if (node != 0) {
        u8 *key = GT_LOAD_P(u8, key_box->chars);
        do {
            u8 *node_key = GT_LOAD_P(u8, node->key);
            u32 node_length = ((const R8TlbU32 *)(node_key - 12))->value;
            u32 key_length = ((const R8TlbU32 *)(key - 12))->value;
            u32 shorter = key_length < node_length ? key_length : node_length;
            u32 order = node_length - key_length;
            u32 compared = (u32)r8_tlb_memcmp_00332170(node_key, key, shorter);
            R8TlbNode *next;
            if (compared != 0u)
                order = compared;
            if ((s32)order < 0) {
                next = GT_LOAD_P(struct R8TlbNode, node->right);
            } else {
                next = GT_LOAD_P(struct R8TlbNode, node->left);
                best = node;
            }
            node = next;
        } while (node != 0);
    }
    return best;
}
