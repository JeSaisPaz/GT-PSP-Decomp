/* GT PSP EBOOT 0x0035b1f8 - rotate a binary tree node left */
#include "r7_cxxrt.h"

void cxxrt_tree_rotate_left_0035b1f8(CxxTreeNode *node, GT_PTR32(CxxTreeNode) *root_slot)
{
    CxxTreeNode *child;
    CxxTreeNode *grandchild;
    CxxTreeNode *parent;

    child = GT_LOAD_P(struct CxxTreeNode, node->right);
    grandchild = GT_LOAD_P(struct CxxTreeNode, child->left);
    GT_STORE_P(node->right , grandchild);
    if (grandchild != 0)
        GT_STORE_P(grandchild->parent , node);
    GT_STORE_P(child->parent , GT_LOAD_P(struct CxxTreeNode, node->parent));
    if (node == GT_LOAD_P(CxxTreeNode, *root_slot)) {
        GT_STORE_P(*root_slot, child);
        GT_STORE_P(node->parent , child);
        GT_STORE_P(child->left , node);
        return;
    }
    parent = GT_LOAD_P(struct CxxTreeNode, node->parent);
    if (node == GT_LOAD_P(struct CxxTreeNode, parent->left)) {
        GT_STORE_P(parent->left , child);
        GT_STORE_P(node->parent , child);
        GT_STORE_P(child->left , node);
        return;
    }
    GT_STORE_P(parent->right , child);
    GT_STORE_P(node->parent , child);
    GT_STORE_P(child->left , node);
}
