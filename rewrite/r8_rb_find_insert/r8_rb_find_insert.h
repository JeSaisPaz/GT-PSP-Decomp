#ifndef R8_RB_FIND_INSERT_H
#define R8_RB_FIND_INSERT_H

#include "../include/gt_types.h"

typedef struct R8RbU32 { u32 value; } __attribute__((packed)) R8RbU32;
typedef struct R8RbNode {
    u8 pad[8];
    GT_PTR32(struct R8RbNode) left;
    GT_PTR32(struct R8RbNode) right;
    GT_PTR32(u8) key;
} __attribute__((packed)) R8RbNode;
typedef struct R8RbTree {
    u32 word0;
    u32 end_marker;
    GT_PTR32(R8RbNode) root;
    GT_PTR32(R8RbNode) leftmost;
} __attribute__((packed)) R8RbTree;
typedef struct R8RbKeyBox { GT_PTR32(u8) chars; } __attribute__((packed)) R8RbKeyBox;
extern s32 r8_rb_memcmp_00332170(const void *a, const void *b, u32 count);
extern R8RbNode *r8_rb_pred_0035b174(R8RbNode *node);
typedef struct R8RbResult {
    GT_PTR32(R8RbNode) node;
    u32 flag;
} R8RbResult;

extern R8RbNode *r8_rb_insert_003e5c90(R8RbTree *tree, u32 zero, R8RbNode *parent, const R8RbKeyBox *key_box);
extern R8RbNode *r8_rb_insert_003f2e48(R8RbTree *tree, u32 zero, R8RbNode *parent, const R8RbKeyBox *key_box);
extern R8RbNode *r8_rb_insert_003f3448(R8RbTree *tree, u32 zero, R8RbNode *parent, const R8RbKeyBox *key_box);
extern R8RbNode *r8_rb_insert_00417e44(R8RbTree *tree, u32 zero, R8RbNode *parent, const R8RbKeyBox *key_box);
extern R8RbNode *r8_rb_insert_004180a4(R8RbTree *tree, u32 zero, R8RbNode *parent, const R8RbKeyBox *key_box);
extern R8RbNode *r8_rb_insert_0042bc7c(R8RbTree *tree, u32 zero, R8RbNode *parent, const R8RbKeyBox *key_box);
extern R8RbNode *r8_rb_insert_0042f3a0(R8RbTree *tree, u32 zero, R8RbNode *parent, const R8RbKeyBox *key_box);

u64 r8_rb_find_insert_003e5d90(R8RbTree *tree, const R8RbKeyBox *key_box);
u64 r8_rb_find_insert_003f2f58(R8RbTree *tree, const R8RbKeyBox *key_box);
u64 r8_rb_find_insert_003f354c(R8RbTree *tree, const R8RbKeyBox *key_box);
u64 r8_rb_find_insert_00417f48(R8RbTree *tree, const R8RbKeyBox *key_box);
u64 r8_rb_find_insert_004181a8(R8RbTree *tree, const R8RbKeyBox *key_box);
u64 r8_rb_find_insert_0042bd7c(R8RbTree *tree, const R8RbKeyBox *key_box);
u64 r8_rb_find_insert_0042f4a0(R8RbTree *tree, const R8RbKeyBox *key_box);

#endif
