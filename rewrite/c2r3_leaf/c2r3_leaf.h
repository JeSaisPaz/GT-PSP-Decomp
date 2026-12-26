/* GT PSP EBOOT 0x00184000..0x001d17ac - small leaf accessors and wrappers. */
#ifndef C2R3_LEAF_H
#define C2R3_LEAF_H
#include "../include/gt_types.h"

typedef struct R3H166Obj { u8 pad_000[0x134]; float value_134; } R3H166Obj;
_Static_assert(offsetof(R3H166Obj, value_134) == 0x134, "value_134");

typedef struct R3H167FObj { u8 pad_000[0x13c]; u32 flags_13c; } R3H167FObj;
_Static_assert(offsetof(R3H167FObj, flags_13c) == 0x13c, "flags_13c");

typedef struct R3H171Entry { u8 pad_000[0x20]; float value_20; float value_24; } R3H171Entry;
_Static_assert(sizeof(R3H171Entry) == 0x28, "R3H171Entry");

typedef struct R3H171TableObj { u8 pad_000[0xa8]; GT_PTR32(R3H171Entry) entries_0a8; } R3H171TableObj;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R3H171TableObj, entries_0a8) == 0xa8, "entries_0a8");
#endif

typedef struct R3H171PairObj {
    u8 pad_000[0x120];
    u32 selector_120;
    u8 pad_124[0x20];
    float value_144;
    float value_148;
    u8 pad_14c[0x0c];
    float value_158;
    float value_15c;
} R3H171PairObj;
_Static_assert(offsetof(R3H171PairObj, selector_120) == 0x120, "selector_120");
_Static_assert(offsetof(R3H171PairObj, value_144) == 0x144, "value_144");
_Static_assert(offsetof(R3H171PairObj, value_148) == 0x148, "value_148");
_Static_assert(offsetof(R3H171PairObj, value_158) == 0x158, "value_158");
_Static_assert(offsetof(R3H171PairObj, value_15c) == 0x15c, "value_15c");

typedef struct R3H171FlagObj { u8 pad_000[0x158]; u8 enabled_158; } R3H171FlagObj;
_Static_assert(offsetof(R3H171FlagObj, enabled_158) == 0x158, "enabled_158");

typedef struct R3LeafBlock { float value_00; float value_04; float value_08; float value_0c; } R3LeafBlock;
typedef struct R3LeafEntry {
    R3LeafBlock block_00;
    u8 rest_10[0x24];
    float value_34;
    u8 trailing_38[8];
} R3LeafEntry;
_Static_assert(offsetof(R3LeafEntry, value_34) == 0x34, "R3LeafEntry value_34");
_Static_assert(sizeof(R3LeafEntry) == 0x40, "R3LeafEntry sizeof");

typedef struct R3LeafItem { u8 data_00[0x10]; } R3LeafItem;
_Static_assert(sizeof(R3LeafItem) == 0x10, "R3LeafItem");

typedef struct R3LeafParent {
    u8 pad_000[0x58];
    GT_PTR32(R3LeafItem) items_58;
    u32 index_5c;
    u8 flag_60;
    u8 pad_061[0x4f];
    GT_PTR32(R3LeafEntry) entries_0b0;
    u32 current_0b4;
} R3LeafParent;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R3LeafParent, items_58) == 0x58, "items_58");
_Static_assert(offsetof(R3LeafParent, index_5c) == 0x5c, "index_5c");
_Static_assert(offsetof(R3LeafParent, flag_60) == 0x60, "flag_60");
_Static_assert(offsetof(R3LeafParent, entries_0b0) == 0xb0, "entries_0b0");
_Static_assert(offsetof(R3LeafParent, current_0b4) == 0xb4, "current_0b4");
#endif

typedef struct R3LeafFlagObj {
    u8 pad_000[0x138];
    u8 flag_138;
    u8 pad_139[3];
    u32 count_13c;
} R3LeafFlagObj;
_Static_assert(offsetof(R3LeafFlagObj, flag_138) == 0x138, "flag_138");
_Static_assert(offsetof(R3LeafFlagObj, count_13c) == 0x13c, "count_13c");

typedef struct R3HLeafScaleObj { u8 pad_000[0x110]; float base_110; } R3HLeafScaleObj;
_Static_assert(offsetof(R3HLeafScaleObj, base_110) == 0x110, "base_110");

typedef struct R3ListLinkNode { u8 pad_000[4]; u32 field_04; } R3ListLinkNode;
typedef struct R3ListLinkOwner {
    u8 pad_000[0x48];
    GT_PTR32(R3ListLinkNode) node_48;
    u32 field_4c;
} R3ListLinkOwner;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R3ListLinkOwner, node_48) == 0x48, "node_48");
_Static_assert(offsetof(R3ListLinkOwner, field_4c) == 0x4c, "field_4c");
#endif

typedef struct R3HLeafTailObj {
    u8 pad_000[0x118];
    u8 member_118;
} R3HLeafTailObj;
_Static_assert(offsetof(R3HLeafTailObj, member_118) == 0x118, "member_118");

typedef struct R3HLeafStringObj {
    u8 pad_000[0x0c];
    u8 member_00c;
    u8 pad_00d[3];
    u8 member_010;
} R3HLeafStringObj;
_Static_assert(offsetof(R3HLeafStringObj, member_00c) == 0x0c, "member_00c");
_Static_assert(offsetof(R3HLeafStringObj, member_010) == 0x10, "member_010");

typedef struct R3HLeafWordPairObj {
    u8 pad_000[0x0c];
    u32 word_00c;
    u32 word_010;
} R3HLeafWordPairObj;
_Static_assert(offsetof(R3HLeafWordPairObj, word_00c) == 0x0c, "word_00c");

typedef struct R3HLeafVtableObj {
    GT_PTR32(u8) vtable_000;
} R3HLeafVtableObj;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(R3HLeafVtableObj) == 4, "R3HLeafVtableObj size");
#endif

extern const u8 r3_table_004f2ed8[];
extern u8 r3_vtable_004caf10[];
extern void fn_00169850(void *self, void *arg);
extern u32 fn_00272ab4(const void *self, const void *table);
extern u32 fn_003815e0(u8 *member, void *);
extern u32 fn_002780d8(const void *key, const void *table);
extern void fn_001b4c6c(const void *self, const void *arg, u32 zero);
extern void fn_001b3574(R3H171FlagObj *obj, u32);
extern u32 fn_001b4a6c(const void *self, u32 first, u32 second);

void r3leaf_0019916c_store_134(R3H166Obj *obj, float value);
u32 r3leaf_00199044_bit1(R3H167FObj *obj);
u32 r3leaf_001993cc_bit0(R3H167FObj *obj);
u32 r3leaf_001a2a7c_construct(const void *first, u32 unused1, u32 unused2);
float r3leaf_001a0b98_entry20(R3H171TableObj *obj, u32 index);
float r3leaf_001a0bb4_entry24(R3H171TableObj *obj, u32 index);
R3LeafEntry *r3leaf_001a4b98_current_entry(R3LeafParent *obj);
u8 *r3leaf_001a4b20_current_entry_plus10(R3LeafParent *obj);
float r3leaf_001a4b38_current_f00(R3LeafParent *obj);
float r3leaf_001a4b50_current_f04(R3LeafParent *obj);
float r3leaf_001a4b68_current_f08(R3LeafParent *obj);
float r3leaf_001a4b80_current_f0c(R3LeafParent *obj);
float r3leaf_001a4bf4_current_f34(R3LeafParent *obj);
R3LeafEntry *r3leaf_001a4c0c_store_current_f34(R3LeafParent *obj, float value);
u32 r3leaf_001a4c70_valid(R3LeafParent *obj);
R3LeafItem *r3leaf_001a4c94_item(R3LeafParent *obj);
u32 r3leaf_001a4ce0_both_set(R3LeafFlagObj *obj);
float r3leaf_001a4e94_scaled(R3HLeafScaleObj *obj);
float r3leaf_001c9180_selector_15c(R3H171PairObj *obj);
float r3leaf_001c919c_selector_158(R3H171PairObj *obj);
float r3leaf_001c91f0_selector_148(R3H171PairObj *obj);
float r3leaf_001c920c_selector_144(R3H171PairObj *obj);
void r3leaf_001b66cc_link(R3ListLinkOwner *owner, R3ListLinkNode *node);
void r3leaf_001b396c_check_and_forward(R3H171FlagObj *obj, u32 value2);
u32 r3leaf_001b07ec_forward_118(R3HLeafTailObj *obj, void *object2);
u32 r3leaf_001c7fd4_read_c(R3HLeafStringObj *obj, void *object2);
u32 r3leaf_001c7fdc_read_10(R3HLeafStringObj *obj, void *object2);
void r3leaf_001b4f30_forward_tail(const void *self, const void *arg);
u32 r3leaf_001b4ba0_list_head(R3HLeafWordPairObj *obj);
u32 r3leaf_001b6c14_lookup_self(const void *key);
void r3leaf_001a4978_swap_args(void *first, void *second);
u8 *r3leaf_001b4884_set_vtable(R3HLeafVtableObj *obj);
#endif
