/* GT PSP EBOOT (EU UCES01245 v2.00) - Range 7 stream and display-list helpers. */
#ifndef GT_R7_STREAM_H
#define GT_R7_STREAM_H

#include "../include/gt_types.h"

static __inline__ __attribute__((unused)) u32 r7st_clz32(u32 value)
{
    return value ? (u32)__builtin_clz(value) : 32u;
}


typedef struct R7StreamEntry {
    u32 value;
    u16 extra;
    u16 pad;
} R7StreamEntry;

typedef struct R7StreamTask {
    u8 pad_0[0x24];
    u8 mode;
    u8 pad_25[0x23];
    R7StreamEntry entries[1];
} R7StreamTask;

typedef struct R7StreamRecord {
    u32 pad_0;
    u32 word_4;
    u32 word_8;
    u32 word_c;
    u32 word_10;
} R7StreamRecord;

typedef struct R7StreamTaggedRecord {
    u32 word[7];
} R7StreamTaggedRecord;

typedef struct R7StreamRecord8 {
    u32 word[8];
} R7StreamRecord8;

typedef struct R7StreamBox {
    u8 pad[0x10];
    s32 origin_a;
    s32 origin_b;
    s32 end_a;
    s32 end_b;
} R7StreamBox;

typedef struct R7StreamSlot32 {
    s32 offset;
    u8 pad_4[0x1c];
} R7StreamSlot32;

typedef struct R7StreamTable {
    u8 pad[0x30];
    R7StreamSlot32 slots[1];
} R7StreamTable;

typedef struct R7StreamTagEntry {
    s8 first;
    s8 second;
    u8 pad_2[6];
} R7StreamTagEntry;

typedef struct R7StreamTagTable {
    u8 prefix[0x4e];
    R7StreamTagEntry entries[1];
} R7StreamTagTable;

typedef struct R7StreamTreeNode {
    u32 word_0;
    u32 word_4;
    u32 key;
    u32 word_c;
    GT_PTR32(struct R7StreamTreeNode) link_10;
    GT_PTR32(struct R7StreamTreeNode) link_14;
    GT_PTR32(GT_PTR32(struct R7StreamTreeNode)) back_slot_18;
} R7StreamTreeNode;

typedef struct R7StreamTree {
    u8 pad[0x14];
    GT_PTR32(R7StreamTreeNode) root;
} R7StreamTree;

typedef struct R7StreamPool {
    u32 word[4];
    s32 count;
    u32 pad_14;
    GT_PTR32(R7StreamTreeNode) free_head;
    R7StreamTreeNode nodes[1];
} R7StreamPool;

typedef struct R7StreamRender {
    u8 reserved_0[0x5c];
    GT_PTR32(u32) cmd_ptr_5c;
    GT_PTR32(u32) ring_ptr_60;
    u8 reserved_64[0x244 - 0x64];
    u32 word_244;
    u8 reserved_248[0x2c0 - 0x248];
    u32 word_2c0;
    u32 word_2c4;
} R7StreamRender;

typedef struct R7StreamSourceQuad {
    u32 word[4];
} R7StreamSourceQuad;

typedef struct R7StreamLinkPair {
    u8 head_a;
    u8 head_b;
} R7StreamLinkPair;

typedef struct R7StreamSlot {
    u8 payload;
    u8 pad_1;
    u8 link_a;
    u8 link_b;
    u8 pad_4[12];
} R7StreamSlot;

typedef struct R7StreamSlotHeader {
    u8 flag;
    u8 pad_1;
    u8 link_a;
    u8 link_b;
    u8 link_c;
    u8 link_d;
    u16 value_6;
    u32 word_8;
    u32 word_c;
} R7StreamSlotHeader;

typedef struct R7StreamSlotTail {
    u8 byte_0;
    u8 byte_1;
    u8 link_a;
    u8 link_b;
    u8 byte_4;
    u8 byte_5;
    u8 flag_6;
    u8 pad_7;
    u16 value_8;
    u16 pad_a;
    u32 copied_c;
} R7StreamSlotTail;

typedef struct R7StreamSlotObject {
    R7StreamSlotHeader header;
    R7StreamSlot slots[30];
    R7StreamSlot tail_f0;
    R7StreamSlotTail tail_200;
    u32 source_210;
} R7StreamSlotObject;

_Static_assert(sizeof(R7StreamEntry) == 8, "R7StreamEntry size");
_Static_assert(offsetof(R7StreamTask, mode) == 0x24, "R7StreamTask.mode");
_Static_assert(offsetof(R7StreamTask, entries) == 0x48, "R7StreamTask.entries");
_Static_assert(sizeof(R7StreamRecord) == 0x14, "R7StreamRecord size");
_Static_assert(offsetof(R7StreamRecord, word_10) == 0x10, "R7StreamRecord.word_10");
_Static_assert(sizeof(R7StreamTaggedRecord) == 0x1c, "R7StreamTaggedRecord size");
_Static_assert(sizeof(R7StreamRecord8) == 0x20, "R7StreamRecord8 size");
_Static_assert(offsetof(R7StreamBox, origin_a) == 0x10, "R7StreamBox.origin_a");
_Static_assert(offsetof(R7StreamBox, end_b) == 0x1c, "R7StreamBox.end_b");
_Static_assert(sizeof(R7StreamSlot32) == 0x20, "R7StreamSlot32 size");
_Static_assert(offsetof(R7StreamTable, slots) == 0x30, "R7StreamTable.slots");
_Static_assert(sizeof(R7StreamTagEntry) == 8, "R7StreamTagEntry size");
_Static_assert(offsetof(R7StreamTagTable, entries) == 0x4e, "R7StreamTagTable.entries");
_Static_assert(sizeof(R7StreamSlot) == 16, "R7StreamSlot size");
_Static_assert(sizeof(R7StreamSlotHeader) == 16, "R7StreamSlotHeader size");
_Static_assert(sizeof(R7StreamSlotTail) == 16, "R7StreamSlotTail size");
_Static_assert(offsetof(R7StreamSlotObject, slots) == 0x10, "R7StreamSlotObject.slots");
_Static_assert(offsetof(R7StreamSlotObject, tail_f0) == 0x1f0, "R7StreamSlotObject.tail_f0");
_Static_assert(offsetof(R7StreamSlotObject, tail_200) == 0x200, "R7StreamSlotObject.tail_200");
_Static_assert(offsetof(R7StreamSlotObject, source_210) == 0x210, "R7StreamSlotObject.source_210");

#if __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(R7StreamTreeNode) == 0x1c, "R7StreamTreeNode size");
_Static_assert(offsetof(R7StreamTreeNode, key) == 8, "R7StreamTreeNode.key");
_Static_assert(offsetof(R7StreamTreeNode, link_10) == 0x10, "R7StreamTreeNode.link_10");
_Static_assert(offsetof(R7StreamTreeNode, link_14) == 0x14, "R7StreamTreeNode.link_14");
_Static_assert(offsetof(R7StreamTreeNode, back_slot_18) == 0x18, "R7StreamTreeNode.back_slot_18");
_Static_assert(offsetof(R7StreamTree, root) == 0x14, "R7StreamTree.root");
_Static_assert(offsetof(R7StreamPool, count) == 0x10, "R7StreamPool.count");
_Static_assert(offsetof(R7StreamPool, free_head) == 0x18, "R7StreamPool.free_head");
_Static_assert(offsetof(R7StreamPool, nodes) == 0x1c, "R7StreamPool.nodes");
_Static_assert(offsetof(R7StreamRender, cmd_ptr_5c) == 0x5c, "R7StreamRender.cmd_ptr_5c");
_Static_assert(offsetof(R7StreamRender, ring_ptr_60) == 0x60, "R7StreamRender.ring_ptr_60");
_Static_assert(offsetof(R7StreamRender, word_244) == 0x244, "R7StreamRender.word_244");
_Static_assert(offsetof(R7StreamRender, word_2c0) == 0x2c0, "R7StreamRender.word_2c0");
_Static_assert(offsetof(R7StreamRender, word_2c4) == 0x2c4, "R7StreamRender.word_2c4");
#endif

float stream_det4x4_0034d400(float m00, float m01, float m02, float m03,
                              float m10, float m11, float m12, float m13,
                              float m20, float m21, float m22, float m23,
                              float m30, float m31, float m32, float m33);
u32 stream_classify_halfword_0034d508(u32 unused, const u16 *word);
void stream_record_assign_0034d740(R7StreamRecord *record, u32 field_a, u32 field_b, u32 field_c, u32 field_d);
void stream_advance_bounded_0034e2bc(u32 *value_ptr, s32 add_a, u32 bound_b, s32 add_c, u32 bound_d);
void stream_task_assign_0034e308(R7StreamTask *task, s32 index, u32 value, u8 mode, u16 extra);
void stream_tag_record_0034e730(R7StreamTaggedRecord *record);
u32 stream_select_third_0034e814(u32 unused1, u32 unused2, u32 value);
void stream_clear_record8_0034e84c(R7StreamRecord8 *record);
void stream_box_assign_0034e93c(R7StreamBox *box, s32 origin_a, s32 origin_b, s32 delta_a, s32 delta_b);
u8 *stream_table_slot_offset_0034f1fc(R7StreamTable *table, s32 index);
s32 stream_bounded_value_0034f210(u32 current, s32 add_a, s32 add_c, u32 bound_b, u32 bound_d);
void stream_tag_table_set_one_00350730(R7StreamTagTable *table, s32 index, s32 value_a, s32 value_b);
void stream_tag_table_set_run_00350760(R7StreamTagTable *table, s32 value_a, s32 value_b);
R7StreamTreeNode *stream_pool_alloc_00350810(R7StreamPool *pool);
void stream_pool_push_node_00350858(R7StreamPool *pool, R7StreamTreeNode *node);
R7StreamTreeNode *stream_tree_find_00350884(R7StreamTree *tree, u32 key);
void stream_tree_unlink_003508e4(u32 unused, R7StreamTreeNode *node);
u32 stream_pack_flags_00351630(u32 field_a, u32 field_b, u32 field_c, u32 field_d, u32 field_e, u32 field_f);
void stream_render_cmd_00353714(R7StreamRender *state, u32 value);
void stream_render_cmd_indexed_003537d0(R7StreamRender *state, s32 base_index, s32 mode, u32 payload);
void stream_render_cmd_shifted_003537f8(float payload_bits, R7StreamRender *state, s32 offset_a, s32 offset_b);
void stream_render_bytes4_00355194(R7StreamRender *state, s32 tag, const R7StreamSourceQuad *src);
void stream_render_bytes3_00355210(R7StreamRender *state, s32 tag, const R7StreamSourceQuad *src);
void stream_slot_relink_a_00355b38(R7StreamSlot *slots, R7StreamLinkPair *links, u8 payload, s32 index);
void stream_slot_relink_b_00355b7c(R7StreamSlot *slots, R7StreamLinkPair *links, u8 payload, s32 index);
void stream_slot_release_00355bc0(R7StreamSlot *slots, R7StreamLinkPair *links, s32 index);
void stream_slot_object_init_00355c14(R7StreamSlotObject *object);

#endif
