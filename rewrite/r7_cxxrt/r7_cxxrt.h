/* GT PSP EBOOT (EU UCES01245 v2.00) - Range 7 C++ runtime helpers. */
#ifndef GT_R7_CXXRT_H
#define GT_R7_CXXRT_H

#include "../include/gt_types.h"

typedef struct CxxListNode {
    GT_PTR32(struct CxxListNode) next;
    GT_PTR32(struct CxxListNode) prev;
} CxxListNode;

typedef struct CxxTreeNode {
    u32 payload;
    GT_PTR32(struct CxxTreeNode) parent;
    GT_PTR32(struct CxxTreeNode) left;
    GT_PTR32(struct CxxTreeNode) right;
} CxxTreeNode;

typedef struct CxxSmallValue {
    u32 word;
    u8 flag;
} CxxSmallValue;

typedef struct CxxPatternHeader {
    s32 length;
    u8 reserved[8];
    s8 bytes[1];
} CxxPatternHeader;

typedef struct CxxFormatSpec {
    u8 reserved[0xc];
    u32 flags;
} CxxFormatSpec;

#if __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(CxxListNode) == 8, "CxxListNode size");
_Static_assert(offsetof(CxxListNode, prev) == 4, "CxxListNode.prev");
_Static_assert(sizeof(CxxTreeNode) == 0x10, "CxxTreeNode size");
_Static_assert(offsetof(CxxTreeNode, parent) == 4, "CxxTreeNode.parent");
_Static_assert(offsetof(CxxTreeNode, left) == 8, "CxxTreeNode.left");
_Static_assert(offsetof(CxxTreeNode, right) == 0xc, "CxxTreeNode.right");
#endif
_Static_assert(offsetof(CxxSmallValue, flag) == 4, "CxxSmallValue.flag");
_Static_assert(offsetof(CxxPatternHeader, bytes) == 0xc, "CxxPatternHeader.bytes");
_Static_assert(offsetof(CxxFormatSpec, flags) == 0xc, "CxxFormatSpec.flags");


void cxxrt_splice_chain_00358018(CxxListNode *first, CxxListNode *other, CxxListNode *last);
void cxxrt_list_insert_before_00358078(CxxListNode *node, CxxListNode *pos);
void cxxrt_list_unlink_00358094(CxxListNode *node);
void cxxrt_tree_rotate_left_0035b1f8(CxxTreeNode *node, GT_PTR32(CxxTreeNode) *root_slot);
void cxxrt_tree_rotate_right_0035b258(CxxTreeNode *node, GT_PTR32(CxxTreeNode) *root_slot);
u32 cxxrt_pattern_suffix_match_0035c568(const s8 *text, s32 text_length, GT_PTR32(const s8) const *pattern_slot);
void cxxrt_small_value_clear_0035d528(CxxSmallValue *value);
u32 cxxrt_small_value_nonzero_0035d534(const CxxSmallValue *value);
u8 *cxxrt_read_varint_0035f614(u8 *cursor, u32 *out);
u8 *cxxrt_read_svarint_0035f648(u8 *cursor, u32 *out);
u32 cxxrt_span_limit_003606a8(u32 unused_first, u32 unused_second, s32 start, s32 end, u32 limit);
void cxxrt_format_conversion_spec_003619b4(const CxxFormatSpec *format, u8 *out, s8 precision);

#endif
