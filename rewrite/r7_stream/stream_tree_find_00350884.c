/* GT PSP EBOOT 0x00350884 - find a key in a stream tree */
#include "r7_stream.h"

R7StreamTreeNode *stream_tree_find_00350884(R7StreamTree *tree, u32 key)
{
    R7StreamTreeNode *node;
    R7StreamTreeNode *cursor;
    R7StreamTreeNode *prev;
    u32 node_key;

    node = GT_LOAD_P(R7StreamTreeNode, tree->root);
    if (node == 0)
        return 0;
    node_key = node->key;
    prev = 0;
    for (;;) {
        cursor = node;
        if (key == node_key)
            break;
        if (key < node_key) {
            node = GT_LOAD_P(struct R7StreamTreeNode, cursor->link_14);
        } else {
            node = GT_LOAD_P(struct R7StreamTreeNode, cursor->link_10);
            cursor = prev;
        }
        if (node == 0) {
            if (cursor == 0)
                return 0;
            return cursor;
        }
        node_key = node->key;
        prev = cursor;
    }
    return cursor;
}
