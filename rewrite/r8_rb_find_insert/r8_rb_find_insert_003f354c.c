/* GT PSP EBOOT 0x003f354c - r8_rb_find_insert_003f354c */
#include "r8_rb_find_insert.h"

u64 r8_rb_find_insert_003f354c(R8RbTree *tree, const R8RbKeyBox *key_box)
{
    R8RbNode *node = GT_LOAD_P(R8RbNode, tree->root);
    R8RbNode *leaf = (R8RbNode *)((u8 *)tree + 4u);
    int predecessor_check = 0;
    int insert_now = 0;
    u32 flag = 0u;
    union { GT_PTR32(R8RbNode) ptr; u32 word; } nd;
    if (node != 0) {
        for (;;) {
            u8 *text = GT_LOAD_P(u8, key_box->chars);
            u32 key_length = ((const R8RbU32 *)(text - 12))->value;
            u8 *node_text = GT_LOAD_P(u8, node->key);
            u32 node_length = ((const R8RbU32 *)(node_text - 12))->value;
            u32 order = key_length - node_length;
            u32 shorter = node_length < key_length ? node_length : key_length;
            u32 compared = (u32)r8_rb_memcmp_00332170(text, node_text, shorter);
            int goes_left;
            R8RbNode *next;
            if (compared != 0u)
                order = compared;
            goes_left = (order >> 31) != 0u;
            next = goes_left ? GT_LOAD_P(struct R8RbNode, node->left) : GT_LOAD_P(struct R8RbNode, node->right);
            if (next != 0) {
                node = next;
                continue;
            }
            leaf = node;
            if (!goes_left)
                predecessor_check = 1;
            break;
        }
    }
    if (!predecessor_check) {
        if (leaf == GT_LOAD_P(R8RbNode, tree->leftmost)) {
            insert_now = 1;
        } else {
            node = r8_rb_pred_0035b174(leaf);
        }
    }
    if (!insert_now) {
        u8 *node_text = GT_LOAD_P(u8, node->key);
        u8 *text = GT_LOAD_P(u8, key_box->chars);
        u32 node_length = ((const R8RbU32 *)(node_text - 12))->value;
        u32 key_length = ((const R8RbU32 *)(text - 12))->value;
        u32 shorter = key_length < node_length ? key_length : node_length;
        u32 order = node_length - key_length;
        u32 compared = (u32)r8_rb_memcmp_00332170(node_text, text, shorter);
        if (compared != 0u)
            order = compared;
        insert_now = (s32)order < 0;
    }
    if (insert_now) {
        node = r8_rb_insert_003f3448(tree, 0u, leaf, key_box);
        flag = 1u;
    }
    GT_STORE_P(nd.ptr , node);
    return ((u64)flag << 32) | (u64)nd.word;
}
