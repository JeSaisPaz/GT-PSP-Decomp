#ifndef R8_INSERT_UNIQUE_H
#define R8_INSERT_UNIQUE_H

#include "../include/gt_types.h"

typedef struct R8IuNode {
    u8 pad[8];
    GT_PTR32(struct R8IuNode) left;
    GT_PTR32(struct R8IuNode) right;
    u32 key;
} __attribute__((packed)) R8IuNode;
typedef struct R8IuTree {
    u32 word0;
    u32 end_marker;
    GT_PTR32(R8IuNode) root;
    GT_PTR32(R8IuNode) leftmost;
} __attribute__((packed)) R8IuTree;
extern R8IuNode *r8_iu_pred_0035b174(R8IuNode *node);

extern R8IuNode *r8_iu_insert_003f581c(R8IuTree *tree, u32 zero, R8IuNode *parent, const u32 *key_pointer);
extern R8IuNode *r8_iu_insert_003fa808(R8IuTree *tree, u32 zero, R8IuNode *parent, const u32 *key_pointer);
extern R8IuNode *r8_iu_insert_003fa92c(R8IuTree *tree, u32 zero, R8IuNode *parent, const u32 *key_pointer);
extern R8IuNode *r8_iu_insert_003fd3ac(R8IuTree *tree, u32 zero, R8IuNode *parent, const u32 *key_pointer);
extern R8IuNode *r8_iu_insert_004192dc(R8IuTree *tree, u32 zero, R8IuNode *parent, const u32 *key_pointer);
extern R8IuNode *r8_iu_insert_0041ad4c(R8IuTree *tree, u32 zero, R8IuNode *parent, const u32 *key_pointer);
extern R8IuNode *r8_iu_insert_00421b2c(R8IuTree *tree, u32 zero, R8IuNode *parent, const u32 *key_pointer);
extern R8IuNode *r8_iu_insert_00427b8c(R8IuTree *tree, u32 zero, R8IuNode *parent, const u32 *key_pointer);
extern R8IuNode *r8_iu_insert_00431280(R8IuTree *tree, u32 zero, R8IuNode *parent, const u32 *key_pointer);

u64 r8_insert_unique_003f58e4(R8IuTree *tree, const u32 *key_pointer);
u64 r8_insert_unique_003fa9fc(R8IuTree *tree, const u32 *key_pointer);
u64 r8_insert_unique_003faad4(R8IuTree *tree, const u32 *key_pointer);
u64 r8_insert_unique_003fd474(R8IuTree *tree, const u32 *key_pointer);
u64 r8_insert_unique_00419458(R8IuTree *tree, const u32 *key_pointer);
u64 r8_insert_unique_0041ae14(R8IuTree *tree, const u32 *key_pointer);
u64 r8_insert_unique_00421d8c(R8IuTree *tree, const u32 *key_pointer);
u64 r8_insert_unique_00427c8c(R8IuTree *tree, const u32 *key_pointer);
u64 r8_insert_unique_00431350(R8IuTree *tree, const u32 *key_pointer);

#endif
