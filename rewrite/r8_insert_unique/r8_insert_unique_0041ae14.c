/* GT PSP EBOOT 0x0041ae14 - r8_insert_unique_0041ae14 */
#include "r8_insert_unique.h"

u64 r8_insert_unique_0041ae14(R8IuTree *tree, const u32 *key_pointer)
{
    R8IuNode *node = GT_LOAD_P(R8IuNode, tree->root);
    R8IuNode *parent = (R8IuNode *)((u8 *)tree + 4u);
    R8IuNode *position = 0;
    int compare_first = 0;
    int inserting = 1;
    u32 flag = 0u;
    union { GT_PTR32(R8IuNode) ptr; u32 word; } nd;
    if (node != 0) {
        u32 key = *key_pointer;
        int goes_left = 0;
        for (;;) {
            R8IuNode *child;
            goes_left = ((s32)key < (s32)node->key);
            child = goes_left ? GT_LOAD_P(struct R8IuNode, node->left) : GT_LOAD_P(struct R8IuNode, node->right);
            if (child == 0) {
                parent = node;
                break;
            }
            node = child;
        }
        position = node;
        compare_first = !goes_left;
    }
    if (!compare_first) {
        R8IuNode *leftmost = GT_LOAD_P(R8IuNode, tree->leftmost);
        if (parent != leftmost) {
            position = r8_iu_pred_0035b174(parent);
            compare_first = 1;
        }
    }
    if (compare_first) {
        u32 predecessor_key = position->key;
        u32 key = *key_pointer;
        inserting = ((s32)predecessor_key < (s32)key);
    }
    if (inserting) {
        position = r8_iu_insert_0041ad4c(tree, 0u, parent, key_pointer);
        flag = 1u;
    }
    GT_STORE_P(nd.ptr , position);
    return ((u64)flag << 32) | (u64)nd.word;
}
