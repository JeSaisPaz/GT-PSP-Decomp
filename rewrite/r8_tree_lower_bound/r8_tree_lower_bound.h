#ifndef R8_TREE_LOWER_BOUND_H
#define R8_TREE_LOWER_BOUND_H

#include "../include/gt_types.h"

typedef struct R8TlbU32 { u32 value; } __attribute__((packed)) R8TlbU32;
typedef struct R8TlbNode {
    u8 pad[8];
    GT_PTR32(struct R8TlbNode) left;
    GT_PTR32(struct R8TlbNode) right;
    GT_PTR32(u8) key;
} __attribute__((packed)) R8TlbNode;
typedef struct R8TlbTree {
    u32 word0;
    u32 end_marker;
    GT_PTR32(R8TlbNode) root;
    GT_PTR32(R8TlbNode) leftmost;
} __attribute__((packed)) R8TlbTree;
typedef struct R8TlbKeyBox { GT_PTR32(u8) chars; } __attribute__((packed)) R8TlbKeyBox;
extern s32 r8_tlb_memcmp_00332170(const void *a, const void *b, u32 count);

R8TlbNode *r8_tree_lower_bound_003f2164(R8TlbTree *tree, const R8TlbKeyBox *key_box);
R8TlbNode *r8_tree_lower_bound_003f2308(R8TlbTree *tree, const R8TlbKeyBox *key_box);
R8TlbNode *r8_tree_lower_bound_003fcd14(R8TlbTree *tree, const R8TlbKeyBox *key_box);
R8TlbNode *r8_tree_lower_bound_0042bb58(R8TlbTree *tree, const R8TlbKeyBox *key_box);
R8TlbNode *r8_tree_lower_bound_0042dd6c(R8TlbTree *tree, const R8TlbKeyBox *key_box);
R8TlbNode *r8_tree_lower_bound_0042df14(R8TlbTree *tree, const R8TlbKeyBox *key_box);

#endif
