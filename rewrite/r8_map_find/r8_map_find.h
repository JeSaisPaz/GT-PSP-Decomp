#ifndef R8_MAP_FIND_H
#define R8_MAP_FIND_H

#include "../include/gt_types.h"

typedef struct R8MfU32 { u32 value; } __attribute__((packed)) R8MfU32;
typedef struct R8MfNode {
    u8 pad[8];
    GT_PTR32(struct R8MfNode) left;
    GT_PTR32(struct R8MfNode) right;
    GT_PTR32(u8) key;
} __attribute__((packed)) R8MfNode;
typedef struct R8MfTree {
    u32 word0;
    u32 end_marker;
    GT_PTR32(R8MfNode) root;
    GT_PTR32(R8MfNode) leftmost;
} __attribute__((packed)) R8MfTree;
typedef struct R8MfKeyBox { GT_PTR32(u8) chars; } __attribute__((packed)) R8MfKeyBox;
extern s32 r8_mf_memcmp_00332170(const void *a, const void *b, u32 count);

R8MfNode *r8_map_find_003ea8b8(R8MfTree *tree, const R8MfKeyBox *key_box);
R8MfNode *r8_map_find_003f2204(R8MfTree *tree, const R8MfKeyBox *key_box);
R8MfNode *r8_map_find_003f23a8(R8MfTree *tree, const R8MfKeyBox *key_box);
R8MfNode *r8_map_find_003fcc10(R8MfTree *tree, const R8MfKeyBox *key_box);
R8MfNode *r8_map_find_003fcdb4(R8MfTree *tree, const R8MfKeyBox *key_box);
R8MfNode *r8_map_find_00409a48(R8MfTree *tree, const R8MfKeyBox *key_box);
R8MfNode *r8_map_find_00417954(R8MfTree *tree, const R8MfKeyBox *key_box);
R8MfNode *r8_map_find_00417b98(R8MfTree *tree, const R8MfKeyBox *key_box);
R8MfNode *r8_map_find_0042d5c4(R8MfTree *tree, const R8MfKeyBox *key_box);

#endif
