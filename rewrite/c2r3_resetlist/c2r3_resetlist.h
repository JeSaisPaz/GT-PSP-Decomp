/* GT PSP EBOOT reset_list wrappers: clear and re-anchor the list owned by a guarded static. */
#ifndef C2R3_RESETLIST_H
#define C2R3_RESETLIST_H
#include "../include/gt_types.h"

typedef struct R3ListNode R3ListNode;
typedef struct R3ListAnchor { u32 reserved_00; } R3ListAnchor;
typedef struct R3ResetList {
    u32 prefix_00;
    R3ListAnchor anchor_04;
    GT_PTR32(R3ListNode) head_08;
    GT_PTR32(R3ListAnchor) tail_0c;
    GT_PTR32(R3ListAnchor) cursor_10;
    u32 count_14;
} R3ResetList;
_Static_assert(offsetof(R3ResetList, anchor_04) == 0x04, "anchor_04");
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R3ResetList, head_08) == 0x08, "head_08");
_Static_assert(offsetof(R3ResetList, tail_0c) == 0x0c, "tail_0c");
_Static_assert(offsetof(R3ResetList, cursor_10) == 0x10, "cursor_10");
_Static_assert(offsetof(R3ResetList, count_14) == 0x14, "count_14");
#endif

extern void list_clear_003e5b60(R3ResetList *list, R3ListNode *node);
extern R3ResetList *static_list_003ec630(void);
R3ListAnchor *r3rl_00186acc_reset_list(void);
extern R3ResetList *static_list_003ec8a8(void);
R3ListAnchor *r3rl_0018bfc8_reset_list(void);
extern R3ResetList *static_list_003ec9b0(void);
R3ListAnchor *r3rl_00190230_reset_list(void);
extern R3ResetList *static_list_003eca98(void);
R3ListAnchor *r3rl_00191a14_reset_list(void);
extern R3ResetList *static_list_003ed9d4(void);
R3ListAnchor *r3rl_00193908_reset_list(void);
extern R3ResetList *static_list_003ef384(void);
R3ListAnchor *r3rl_001967d4_reset_list(void);
extern R3ResetList *static_list_003ef7c0(void);
R3ListAnchor *r3rl_001971c0_reset_list(void);
extern R3ResetList *static_list_003f0318(void);
R3ListAnchor *r3rl_0019a1e8_reset_list(void);
extern R3ResetList *static_list_003f0b68(void);
R3ListAnchor *r3rl_0019d5c4_reset_list(void);
extern R3ResetList *static_list_003f0be8(void);
R3ListAnchor *r3rl_0019d668_reset_list(void);
extern R3ResetList *static_list_003f2dc0(void);
R3ListAnchor *r3rl_001a0c58_reset_list(void);
extern R3ResetList *static_list_003f9278(void);
R3ListAnchor *r3rl_001afa58_reset_list(void);
extern R3ResetList *static_list_003fa51c(void);
R3ListAnchor *r3rl_001b3334_reset_list(void);
extern R3ResetList *static_list_003fa5f4(void);
R3ListAnchor *r3rl_001b5cbc_reset_list(void);
extern R3ResetList *static_list_003fb624(void);
R3ListAnchor *r3rl_001b8c98_reset_list(void);
extern R3ResetList *static_list_003fbce4(void);
R3ListAnchor *r3rl_001bc67c_reset_list(void);
extern R3ResetList *static_list_003fc754(void);
R3ListAnchor *r3rl_001bece8_reset_list(void);
extern R3ResetList *static_list_003fe1d0(void);
R3ListAnchor *r3rl_001c7100_reset_list(void);
extern R3ResetList *static_list_003ff524(void);
R3ListAnchor *r3rl_001cc398_reset_list(void);
#endif
