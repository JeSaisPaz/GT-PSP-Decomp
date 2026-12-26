/* GT PSP EBOOT Range 1b - typed leaf operations and object views. */
#ifndef GT_R1B_LEAVES_H
#define GT_R1B_LEAVES_H
#include "../include/gt_types.h"
#include "../include/types/car_parameter.h"
#include "../include/types/driver_parameter.h"
#include "../include/types/organizer.h"

static __inline__ __attribute__((unused)) float r1b_f(u32 b)
{
    float f;
    __builtin_memcpy(&f, &b, 4);
    return f;
}
static __inline__ __attribute__((unused)) u32 r1b_b(float f)
{
    u32 b;
    __builtin_memcpy(&b, &f, 4);
    return b;
}
static __inline__ __attribute__((unused)) u32 r1b_fsub(u32 a, u32 b)
{
    return r1b_b(r1b_f(a) - r1b_f(b));
}
static __inline__ __attribute__((unused)) u32 r1b_fmul(u32 a, u32 b)
{
    return r1b_b(r1b_f(a) * r1b_f(b));
}
static __inline__ __attribute__((unused)) void r1b_leave_v1(const void *value)
{
#if defined(__mips__)
    __asm__ volatile("move $3, %0" : : "r"(value) : "$3");
#else
    (void)value;
#endif
}

/* -------------------------------------------------------------------------- */
/* SceneTexSet (0x66F64..0x674FC) and small scene helpers                      */
/* -------------------------------------------------------------------------- */
typedef struct R1bVec3 {
    float x;
    float y;
    float z;
} R1bVec3;
_Static_assert(sizeof(R1bVec3) == 12, "R1bVec3 size");
_Static_assert(offsetof(R1bVec3, y) == 4, "R1bVec3 y");
_Static_assert(offsetof(R1bVec3, z) == 8, "R1bVec3 z");

typedef struct SceneTexSetData {
    u8 pad_000[0x0c];
    u32 field_0c;
    u32 field_10[3];
    u8 pad_01c[0x14];
    u8 field_30;
    u8 pad_031[0x17];
    u32 field_48[2];
    u32 field_50[2];
    u32 field_58[5];
    u32 field_6c;
    u32 field_70;
    u32 field_74;
    u32 field_78;
    u32 field_7c;
    u8 pad_080[0xd4];
    u32 field_154;
    u8 pad_158[0x1d8];
    u16 field_330[3];
} SceneTexSetData;
_Static_assert(offsetof(SceneTexSetData, field_0c) == 0x0c, "SceneTexSetData field_0c");
_Static_assert(offsetof(SceneTexSetData, field_10) == 0x10, "SceneTexSetData field_10");
_Static_assert(offsetof(SceneTexSetData, field_30) == 0x30, "SceneTexSetData field_30");
_Static_assert(offsetof(SceneTexSetData, field_48) == 0x48, "SceneTexSetData field_48");
_Static_assert(offsetof(SceneTexSetData, field_50) == 0x50, "SceneTexSetData field_50");
_Static_assert(offsetof(SceneTexSetData, field_58) == 0x58, "SceneTexSetData field_58");
_Static_assert(offsetof(SceneTexSetData, field_6c) == 0x6c, "SceneTexSetData field_6c");
_Static_assert(offsetof(SceneTexSetData, field_70) == 0x70, "SceneTexSetData field_70");
_Static_assert(offsetof(SceneTexSetData, field_74) == 0x74, "SceneTexSetData field_74");
_Static_assert(offsetof(SceneTexSetData, field_78) == 0x78, "SceneTexSetData field_78");
_Static_assert(offsetof(SceneTexSetData, field_7c) == 0x7c, "SceneTexSetData field_7c");
_Static_assert(offsetof(SceneTexSetData, field_154) == 0x154, "SceneTexSetData field_154");
_Static_assert(offsetof(SceneTexSetData, field_330) == 0x330, "SceneTexSetData field_330");

typedef struct SceneTexSet {
    u8 pad_00[4];
    GT_PTR32(SceneTexSetData) data;
} SceneTexSet;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(SceneTexSet, data) == 4, "SceneTexSet data");
#endif

typedef struct R1bVecBlock3ec {
    u8 pad_000[0x3ec];
    R1bVec3 vec;
    u8 field_3f8;
} R1bVecBlock3ec;
_Static_assert(offsetof(R1bVecBlock3ec, vec) == 0x3ec, "R1bVecBlock3ec vec");
_Static_assert(offsetof(R1bVecBlock3ec, field_3f8) == 0x3f8, "R1bVecBlock3ec field_3f8");

typedef struct R1bSceneBlockRef {
    u8 pad_00[4];
    GT_PTR32(R1bVecBlock3ec) block;
} R1bSceneBlockRef;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R1bSceneBlockRef, block) == 4, "R1bSceneBlockRef block");
#endif

typedef struct R1bVecBlock18 {
    u8 pad_000[0x18];
    R1bVec3 vec;
} R1bVecBlock18;
_Static_assert(offsetof(R1bVecBlock18, vec) == 0x18, "R1bVecBlock18 vec");

typedef struct R1bVecHolder5c {
    u8 pad_00[0x5c];
    GT_PTR32(R1bVecBlock18) block;
} R1bVecHolder5c;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R1bVecHolder5c, block) == 0x5c, "R1bVecHolder5c block");
#endif

typedef struct R1bObject50 {
    u8 pad_00[0x50];
    u32 field_50;
} R1bObject50;
_Static_assert(offsetof(R1bObject50, field_50) == 0x50, "R1bObject50 field_50");

typedef struct R1bFloat170 {
    u8 pad_000[0x170];
    float value;
} R1bFloat170;
_Static_assert(offsetof(R1bFloat170, value) == 0x170, "R1bFloat170 value");

typedef struct R1bBlock48 {
    u8 pad_00[0x48];
    u32 value;
} R1bBlock48;
_Static_assert(offsetof(R1bBlock48, value) == 0x48, "R1bBlock48 value");

typedef struct R1bPtrC48 {
    u8 pad_00[0x0c];
    GT_PTR32(R1bBlock48) block;
} R1bPtrC48;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R1bPtrC48, block) == 0x0c, "R1bPtrC48 block");
#endif

/* -------------------------------------------------------------------------- */
/* Pair arrays and small retainer objects (0x83094..0x87208)                   */
/* -------------------------------------------------------------------------- */
typedef struct R1bPair8 {
    u32 first;
    u32 second;
} R1bPair8;
_Static_assert(sizeof(R1bPair8) == 8, "R1bPair8 size");

typedef struct R1bPairRangeAt8 {
    u8 pad_00[8];
    GT_PTR32(R1bPair8) begin;
    GT_PTR32(R1bPair8) end;
} R1bPairRangeAt8;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R1bPairRangeAt8, begin) == 0x08, "R1bPairRangeAt8 begin");
_Static_assert(offsetof(R1bPairRangeAt8, end) == 0x0c, "R1bPairRangeAt8 end");
#endif

typedef struct R1bPairRangeAtC {
    u8 pad_00[0x0c];
    GT_PTR32(R1bPair8) begin;
    GT_PTR32(R1bPair8) end;
} R1bPairRangeAtC;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R1bPairRangeAtC, begin) == 0x0c, "R1bPairRangeAtC begin");
_Static_assert(offsetof(R1bPairRangeAtC, end) == 0x10, "R1bPairRangeAtC end");
#endif

typedef struct R1bTarget10 {
    u8 pad_000[0x10];
    GT_PTR32(void) value;
} R1bTarget10;
_Static_assert(offsetof(R1bTarget10, value) == 0x10, "R1bTarget10 value");

typedef struct R1bTarget10Ref {
    GT_PTR32(R1bTarget10) target;
} R1bTarget10Ref;
_Static_assert(offsetof(R1bTarget10Ref, target) == 0, "R1bTarget10Ref target");

typedef struct R1bFirstWord {
    u32 value;
} R1bFirstWord;
_Static_assert(offsetof(R1bFirstWord, value) == 0, "R1bFirstWord value");

typedef struct R1bObject1c4 {
    u8 pad_000[0x1c4];
    u8 flag;
} R1bObject1c4;
_Static_assert(offsetof(R1bObject1c4, flag) == 0x1c4, "R1bObject1c4 flag");

/* Session object at OrganizerData.object_5b8. */
typedef struct R1bSessionObject {
    u8 pad_00[0x1c];
    u32 field_1c;
    u32 field_20;
    u32 field_24;
    u32 field_28;
    u32 field_2c;
    u8 pad_30[4];
    u32 field_34;
} R1bSessionObject;
_Static_assert(offsetof(R1bSessionObject, field_1c) == 0x1c, "R1bSessionObject field_1c");
_Static_assert(offsetof(R1bSessionObject, field_20) == 0x20, "R1bSessionObject field_20");
_Static_assert(offsetof(R1bSessionObject, field_24) == 0x24, "R1bSessionObject field_24");
_Static_assert(offsetof(R1bSessionObject, field_28) == 0x28, "R1bSessionObject field_28");
_Static_assert(offsetof(R1bSessionObject, field_2c) == 0x2c, "R1bSessionObject field_2c");
_Static_assert(offsetof(R1bSessionObject, field_34) == 0x34, "R1bSessionObject field_34");

/* -------------------------------------------------------------------------- */
/* MReplayInfo (0x8ABA8..0x8ABF4)                                              */
/* -------------------------------------------------------------------------- */
typedef struct R1bReplayFrame {
    u32 words[8];
} R1bReplayFrame;
_Static_assert(sizeof(R1bReplayFrame) == 0x20, "R1bReplayFrame size");

typedef struct MReplayInfoData {
    u8 pad_000[0x184];
    GT_PTR32(R1bReplayFrame) frames;            /* +0x184 */
    u8 pad_188[0x18];
    GT_PTR32(CarParameter) car_parameters[4];   /* +0x1A0 */
    GT_PTR32(CarDriverParameter) driver_parameters[4][2]; /* +0x1B0 */
    u32 word_1d0;                      /* +0x1D0 */
} MReplayInfoData;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(MReplayInfoData, frames) == 0x184, "MReplayInfoData frames");
_Static_assert(offsetof(MReplayInfoData, car_parameters) == 0x1a0, "MReplayInfoData car_parameters");
_Static_assert(offsetof(MReplayInfoData, driver_parameters) == 0x1b0, "MReplayInfoData driver_parameters");
_Static_assert(offsetof(MReplayInfoData, word_1d0) == 0x1d0, "MReplayInfoData word_1d0");
#endif

typedef struct MReplayInfo {
    GT_PTR32(MReplayInfoData) data;
} MReplayInfo;
_Static_assert(offsetof(MReplayInfo, data) == 0, "MReplayInfo data");

/* -------------------------------------------------------------------------- */
/* Replay buffer / track (0x8D424..0x8D568) and indexed table (0x9D3F4)        */
/* -------------------------------------------------------------------------- */
typedef struct R1bReplayTrack {
    u8 pad_00[0x2c];
    GT_PTR32(u8) ghost_buffers[2];              /* +0x2C */
    u8 pad_34[0x10];
    GT_PTR32(void) records_44[2];               /* +0x44 */
    u8 pad_4c[4];
    u32 times_50[2];                   /* +0x50 */
    u32 limit_58;                      /* +0x58 */
    u32 unk_5c;
    u32 unk_60;
    u8 pad_64[4];
    u8 flag_68;
    u8 flag_69;
    u8 flag_6a;
    u8 pad_6b;
    u8 flag_6c;
    u8 pad_6d[3];
    s32 cursor_70;
    s32 cursor_74;
} R1bReplayTrack;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R1bReplayTrack, ghost_buffers) == 0x2c, "R1bReplayTrack ghost_buffers");
_Static_assert(offsetof(R1bReplayTrack, records_44) == 0x44, "R1bReplayTrack records_44");
_Static_assert(offsetof(R1bReplayTrack, times_50) == 0x50, "R1bReplayTrack times_50");
_Static_assert(offsetof(R1bReplayTrack, limit_58) == 0x58, "R1bReplayTrack limit_58");
_Static_assert(offsetof(R1bReplayTrack, unk_5c) == 0x5c, "R1bReplayTrack unk_5c");
_Static_assert(offsetof(R1bReplayTrack, unk_60) == 0x60, "R1bReplayTrack unk_60");
_Static_assert(offsetof(R1bReplayTrack, flag_68) == 0x68, "R1bReplayTrack flag_68");
_Static_assert(offsetof(R1bReplayTrack, flag_69) == 0x69, "R1bReplayTrack flag_69");
_Static_assert(offsetof(R1bReplayTrack, flag_6a) == 0x6a, "R1bReplayTrack flag_6a");
_Static_assert(offsetof(R1bReplayTrack, flag_6c) == 0x6c, "R1bReplayTrack flag_6c");
_Static_assert(offsetof(R1bReplayTrack, cursor_70) == 0x70, "R1bReplayTrack cursor_70");
_Static_assert(offsetof(R1bReplayTrack, cursor_74) == 0x74, "R1bReplayTrack cursor_74");
#endif

typedef struct R1bReplayBuffer {
    u8 pad_00[0x11];
    u8 flag_11;
    u8 pad_12[0x8e];
    u8 flag_a0;
} R1bReplayBuffer;
_Static_assert(offsetof(R1bReplayBuffer, flag_11) == 0x11, "R1bReplayBuffer flag_11");
_Static_assert(offsetof(R1bReplayBuffer, flag_a0) == 0xa0, "R1bReplayBuffer flag_a0");

typedef struct R1bReplayBufferHandle {
    GT_PTR32(R1bReplayBuffer) buffer;
} R1bReplayBufferHandle;
_Static_assert(offsetof(R1bReplayBufferHandle, buffer) == 0, "R1bReplayBufferHandle buffer");

typedef struct R1bIndexedWordTable {
    u8 pad_00[0x20];
    GT_PTR32(u32) entries;
} R1bIndexedWordTable;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R1bIndexedWordTable, entries) == 0x20, "R1bIndexedWordTable entries");
#endif

/* -------------------------------------------------------------------------- */
/* Display timer/table record (0x8F230..0x8FAC8)                              */
/* -------------------------------------------------------------------------- */
typedef struct R1bDisplayRecord {
    u16 field_00;
    u8 field_02;
    u8 pad_03[5];
    u32 field_08;
    u16 field_0c;
    u16 field_0e;
    u32 field_10;
    u16 field_14;
    u8 pad_16[0x120 - 0x16];
    u32 field_120;
    u8 field_124;
    u8 pad_125[0x138 - 0x125];
    u8 field_138;
    u8 field_139;
    u8 pad_13a[0x143 - 0x13a];
    u8 tail_143[5];
    u8 pad_148[4];
} R1bDisplayRecord;
_Static_assert(offsetof(R1bDisplayRecord, field_08) == 0x08, "R1bDisplayRecord field_08");
_Static_assert(offsetof(R1bDisplayRecord, field_0c) == 0x0c, "R1bDisplayRecord field_0c");
_Static_assert(offsetof(R1bDisplayRecord, field_0e) == 0x0e, "R1bDisplayRecord field_0e");
_Static_assert(offsetof(R1bDisplayRecord, field_10) == 0x10, "R1bDisplayRecord field_10");
_Static_assert(offsetof(R1bDisplayRecord, field_14) == 0x14, "R1bDisplayRecord field_14");
_Static_assert(offsetof(R1bDisplayRecord, field_120) == 0x120, "R1bDisplayRecord field_120");
_Static_assert(offsetof(R1bDisplayRecord, field_124) == 0x124, "R1bDisplayRecord field_124");
_Static_assert(offsetof(R1bDisplayRecord, field_138) == 0x138, "R1bDisplayRecord field_138");
_Static_assert(offsetof(R1bDisplayRecord, field_139) == 0x139, "R1bDisplayRecord field_139");
_Static_assert(offsetof(R1bDisplayRecord, tail_143) == 0x143, "R1bDisplayRecord tail_143");
_Static_assert(sizeof(R1bDisplayRecord) == 0x14c, "R1bDisplayRecord size");

typedef struct R1bDisplayTimer {
    u8 pad_0000[0x2c];
    u32 field_2c;
    GT_PTR32(void) callback;                    /* +0x30 */
    GT_PTR32(void) callback_arg;                /* +0x34 */
    u8 pad_0038[0x8448 - 0x38];
    u8 active;                         /* +0x8448 */
    u8 pad_8449[3];
    float time_left;                   /* +0x844c */
    float elapsed;                     /* +0x8450 */
    float previous_time;               /* +0x8454 */
    float start_time;                  /* +0x8458 */
    float end_time;                    /* +0x845c */
    u32 step_ms;                       /* +0x8460 */
    u8 pad_8464[4];
} R1bDisplayTimer;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R1bDisplayTimer, field_2c) == 0x2c, "R1bDisplayTimer field_2c");
_Static_assert(offsetof(R1bDisplayTimer, callback) == 0x30, "R1bDisplayTimer callback");
_Static_assert(offsetof(R1bDisplayTimer, callback_arg) == 0x34, "R1bDisplayTimer callback_arg");
_Static_assert(offsetof(R1bDisplayTimer, active) == 0x8448, "R1bDisplayTimer active");
_Static_assert(offsetof(R1bDisplayTimer, time_left) == 0x844c, "R1bDisplayTimer time_left");
_Static_assert(offsetof(R1bDisplayTimer, elapsed) == 0x8450, "R1bDisplayTimer elapsed");
_Static_assert(offsetof(R1bDisplayTimer, previous_time) == 0x8454, "R1bDisplayTimer previous_time");
_Static_assert(offsetof(R1bDisplayTimer, start_time) == 0x8458, "R1bDisplayTimer start_time");
_Static_assert(offsetof(R1bDisplayTimer, end_time) == 0x845c, "R1bDisplayTimer end_time");
_Static_assert(offsetof(R1bDisplayTimer, step_ms) == 0x8460, "R1bDisplayTimer step_ms");
_Static_assert(sizeof(R1bDisplayTimer) == 0x8468, "R1bDisplayTimer size");
#endif

typedef struct R1bDisplayRef {
    GT_PTR32(R1bDisplayTimer) timer;
} R1bDisplayRef;
_Static_assert(offsetof(R1bDisplayRef, timer) == 0, "R1bDisplayRef timer");

/* -------------------------------------------------------------------------- */
/* Gadget condition (0x8FD08..0x8FDBC) and game condition (0x9006C..0x9017C)    */
/* -------------------------------------------------------------------------- */
typedef struct R1bGadgetUnit {
    float values[3];
    s8 type;
    u8 pad_0d[3];
    u8 rest_10[0x10];
} R1bGadgetUnit;
_Static_assert(sizeof(R1bGadgetUnit) == 0x20, "R1bGadgetUnit size");
_Static_assert(offsetof(R1bGadgetUnit, type) == 0x0c, "R1bGadgetUnit type");

typedef struct R1bGadgetConditionData {
    u8 pad_00[4];
    s32 unit_count;
    GT_PTR32(R1bGadgetUnit) units;
} R1bGadgetConditionData;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R1bGadgetConditionData, unit_count) == 4, "R1bGadgetConditionData unit_count");
_Static_assert(offsetof(R1bGadgetConditionData, units) == 8, "R1bGadgetConditionData units");
#endif

typedef struct R1bGadgetCondition {
    GT_PTR32(R1bGadgetConditionData) data;
} R1bGadgetCondition;
_Static_assert(offsetof(R1bGadgetCondition, data) == 0, "R1bGadgetCondition data");

typedef struct R1bGameConditionRecord {
    s32 kind;
    s32 values[3];
} R1bGameConditionRecord;
_Static_assert(sizeof(R1bGameConditionRecord) == 0x10, "R1bGameConditionRecord size");

typedef struct R1bGameConditionState {
    s32 kind;
    s32 value;
} R1bGameConditionState;
_Static_assert(sizeof(R1bGameConditionState) == 8, "R1bGameConditionState size");

typedef struct R1bGameConditionData {
    u32 field_00;
    R1bGameConditionRecord record;
    R1bGameConditionState state;
    u32 flags;
    u32 word_20;
} R1bGameConditionData;
_Static_assert(offsetof(R1bGameConditionData, record) == 0x04, "R1bGameConditionData record");
_Static_assert(offsetof(R1bGameConditionData, state) == 0x14, "R1bGameConditionData state");
_Static_assert(offsetof(R1bGameConditionData, flags) == 0x1c, "R1bGameConditionData flags");
_Static_assert(offsetof(R1bGameConditionData, word_20) == 0x20, "R1bGameConditionData word_20");
_Static_assert(sizeof(R1bGameConditionData) == 0x24, "R1bGameConditionData size");

typedef struct R1bGameCondition {
    GT_PTR32(R1bGameConditionData) data;
} R1bGameCondition;
_Static_assert(offsetof(R1bGameCondition, data) == 0, "R1bGameCondition data");

/* -------------------------------------------------------------------------- */
/* Misc small typed objects                                                   */
/* -------------------------------------------------------------------------- */
typedef struct R1bWriter {
    u8 pad_00[0x18];
    u8 full;
} R1bWriter;
_Static_assert(offsetof(R1bWriter, full) == 0x18, "R1bWriter full");

typedef struct R1bAfterfireState {
    u8 pad_00[0x70];
    u8 active;
} R1bAfterfireState;
_Static_assert(offsetof(R1bAfterfireState, active) == 0x70, "R1bAfterfireState active");

typedef struct R1bAfterfireRef {
    GT_PTR32(R1bAfterfireState) state;
} R1bAfterfireRef;
_Static_assert(offsetof(R1bAfterfireRef, state) == 0, "R1bAfterfireRef state");

typedef struct R1bHandleTail4 {
    u8 tag;
    u8 pad_01[3];
} R1bHandleTail4;
_Static_assert(offsetof(R1bHandleTail4, tag) == 0, "R1bHandleTail4 tag");

/* -------------------------------------------------------------------------- */
/* Function address macros and prototypes                                     */
/* -------------------------------------------------------------------------- */
#define race_operator_slot_account_car_parameter FUN_0005954c
#define race_operator_slot_account_fixed_car_parameter FUN_0005955c
#define race_operator_slot_clear_driver FUN_000599c8
#define organizer_set_entry_reset_flag FUN_00059fe4
#define organizer_entry_name FUN_0005a524
#define organizer_entry_code FUN_0005a54c
#define organizer_entry_driver_index FUN_0005a5a0
#define organizer_entry_driving_slot_id FUN_0005a61c
#define organizer_pause_clear FUN_00061f30
#define organizer_pause_set_unavailable FUN_00061f54
#define organizer_pause_set_driver_disp FUN_00061f70
#define r1b_first_word_clear_00062388 FUN_00062388
#define r1b_leaf_00062918 FUN_00062918
#define r1b_object_set_flag1c4_000653c4 FUN_000653c4
#define scene_texset_flag_30 FUN_00066f64
#define scene_texset_array_10_at FUN_00066f70
#define scene_texset_array_48_at FUN_00067010
#define scene_texset_array_50_at FUN_00067038
#define scene_texset_array_58_at FUN_00067060
#define scene_texset_field_7c FUN_0006708c
#define scene_texset_field_6c FUN_000670a4
#define scene_texset_field_70 FUN_000670c8
#define scene_texset_flag_154 FUN_00067120
#define scene_texset_field_0c FUN_000672f4
#define scene_texset_set_pair_74 FUN_00067344
#define scene_texset_field_330 FUN_000674e8
#define scene_texset_set_field_330 FUN_000674fc
#define r1b_scene_vec_copy_5c_0006e3b8 FUN_0006e3b8
#define r1b_leaf_000789d0 FUN_000789d0
#define r1b_leaf_000789e0 FUN_000789e0
#define r1b_scene_vec_copy_3ec_00078b18 FUN_00078b18
#define r1b_scene_block_set_3f8_00078b3c FUN_00078b3c
#define r1b_object_field50_nonzero_0007938c FUN_0007938c
#define r1b_float170_reset_00080fe4 FUN_00080fe4
#define r1b_ptr_c_block48_00081268 FUN_00081268
#define r1b_pair_range8_at_00083094 FUN_00083094
#define r1b_pair_range8_count_000830a4 FUN_000830a4
#define r1b_pair_rangec_at_000844c4 FUN_000844c4
#define r1b_pair_rangec_count_000844d4 FUN_000844d4
#define r1b_target10_set_00085bb4 FUN_00085bb4
#define r1b_session_object_clear_00087208 FUN_00087208
#define mreplayinfo_frame_at FUN_0008aba8
#define mreplayinfo_car_parameter FUN_0008abe0
#define mreplayinfo_driver_parameter FUN_0008abf4
#define r1b_pair_clear_0008b3cc FUN_0008b3cc
#define replay_track_reset_buffers_0008d424 FUN_0008d424
#define replay_track_reset_limit_0008d44c FUN_0008d44c
#define replay_track_limit_state_0008d488 FUN_0008d488
#define replay_track_ghost_buffer_0008d4a0 FUN_0008d4a0
#define replay_buffer_set_flag_11_0008d534 FUN_0008d534
#define replay_buffer_flag_a0_0008d568 FUN_0008d568
#define display_timer_clear_countdown_0008f230 FUN_0008f230
#define display_timer_set_callback_0008f244 FUN_0008f244
#define display_timer_set_field_2c_0008f62c FUN_0008f62c
#define display_timer_set_step_ms_0008f638 FUN_0008f638
#define display_timer_time_left_0008f6c0 FUN_0008f6c0
#define display_record_clear_0008fac8 FUN_0008fac8
#define gadget_condition_clear_count_0008fd08 FUN_0008fd08
#define gadget_condition_unit_at_0008fd38 FUN_0008fd38
#define gadget_condition_serialized_size_0008fdbc FUN_0008fdbc
#define r1b_leaf_00090020 FUN_00090020
#define game_condition_clear_0009006c FUN_0009006c
#define game_condition_set_field0_000900f4 FUN_000900f4
#define game_condition_record_00090100 FUN_00090100
#define game_condition_record_rw_0009010c FUN_0009010c
#define game_condition_state_0009014c FUN_0009014c
#define game_condition_flags_0009017c FUN_0009017c
#define writer_mark_full_00090e10 FUN_00090e10
#define organizer_handler_set_00092cc8 FUN_00092cc8
#define r1b_handle_tail_init_00092d7c FUN_00092d7c
#define CarDriverParameter__assist_tcs FUN_00092fdc
#define CarDriverParameter__steering_assist_type FUN_00093030
#define CarDriverParameter__set_steering_assist_type FUN_0009303c
#define CarDriverParameter__assist_4was FUN_00093060
#define CarDriverParameter__set_assist_4was FUN_00093070
#define CarDriverParameter__active_brake_level FUN_0009307c
#define CarDriverParameter__set_active_brake_level FUN_00093088
#define CarDriverParameter__rta_unadjustable FUN_00093094
#define CarDriverParameter__set_rta_unadjustable FUN_000930a0
#define CarDriverParameter__academy_flag FUN_000930b8
#define CarDriverParameter__set_academy_flag FUN_000930c8
#define CarDriverParameter__state FUN_000930d4
#define CarDriverParameter__set_unk_b2 FUN_0009315c
#define r1b_vec3_cross_000956d8 FUN_000956d8
#define r1b_afterfire_active_00095e34 FUN_00095e34
#define r1b_indexed_table_set_0009d3f4 FUN_0009d3f4
#define r1b_leaf_0009d978 FUN_0009d978
#define r1b_leaf_0009f64c FUN_0009f64c
#define r1b_leaf_000a17f4 FUN_000a17f4
#define CarParameter__team_id FUN_000a1944
#define CarParameter__set_team_id FUN_000a1950
#define CarParameter__set_race_class_id FUN_000a1968

CarParameterHandle *race_operator_slot_account_car_parameter(RaceOperatorSlot *self);
CarParameterHandle *race_operator_slot_account_fixed_car_parameter(RaceOperatorSlot *self);
u8 *race_operator_slot_clear_driver(RaceOperatorSlot *self, u32 driver);
u32 organizer_set_entry_reset_flag(OrganizerData *self, u32 entry);
char *organizer_entry_name(OrganizerHandle *self, u32 index);
u8 *organizer_entry_code(OrganizerHandle *self, u32 index);
s32 organizer_entry_driver_index(OrganizerHandle *self, u32 index);
s32 organizer_entry_driving_slot_id(OrganizerHandle *self, u32 index);
void organizer_pause_clear(OrganizerPause *self);
u32 organizer_pause_set_unavailable(OrganizerPause *self);
u32 organizer_pause_set_driver_disp(OrganizerPause *self);
void r1b_first_word_clear_00062388(R1bFirstWord *self);
void r1b_leaf_00062918(void);
void r1b_object_set_flag1c4_000653c4(R1bObject1c4 *self, u32 value_word);
u32 scene_texset_flag_30(SceneTexSet *self);
u32 scene_texset_array_10_at(SceneTexSet *self, u32 index);
u32 scene_texset_array_48_at(SceneTexSet *self, u32 index);
u32 scene_texset_array_50_at(SceneTexSet *self, u32 index);
u32 scene_texset_array_58_at(SceneTexSet *self, u32 index);
u32 scene_texset_field_7c(SceneTexSet *self);
u32 scene_texset_field_6c(SceneTexSet *self);
u32 scene_texset_field_70(SceneTexSet *self);
u32 scene_texset_flag_154(SceneTexSet *self);
u32 scene_texset_field_0c(SceneTexSet *self);
u32 scene_texset_set_pair_74(SceneTexSet *self, const R1bPair8 *pair);
u32 scene_texset_field_330(SceneTexSet *self, u32 index);
SceneTexSetData *scene_texset_set_field_330(SceneTexSet *self, u32 index, u32 value_word);
R1bVec3 *r1b_scene_vec_copy_5c_0006e3b8(R1bVecHolder5c *self, const R1bVec3 *source);
float r1b_leaf_000789d0(void);
float r1b_leaf_000789e0(void);
R1bVec3 *r1b_scene_vec_copy_3ec_00078b18(R1bSceneBlockRef *self, const R1bVec3 *source);
R1bVecBlock3ec *r1b_scene_block_set_3f8_00078b3c(R1bSceneBlockRef *self, u32 value_word);
u32 r1b_object_field50_nonzero_0007938c(R1bObject50 *self);
float r1b_float170_reset_00080fe4(R1bFloat170 *self);
u32 r1b_ptr_c_block48_00081268(R1bPtrC48 *self);
R1bPair8 *r1b_pair_range8_at_00083094(R1bPairRangeAt8 *self, u32 index);
u32 r1b_pair_range8_count_000830a4(R1bPairRangeAt8 *self);
R1bPair8 *r1b_pair_rangec_at_000844c4(R1bPairRangeAtC *self, u32 index);
u32 r1b_pair_rangec_count_000844d4(R1bPairRangeAtC *self);
R1bTarget10 *r1b_target10_set_00085bb4(R1bTarget10Ref *self, void *value);
void r1b_session_object_clear_00087208(R1bSessionObject *self);
R1bReplayFrame *mreplayinfo_frame_at(MReplayInfo *self, u32 index);
CarParameter *mreplayinfo_car_parameter(MReplayInfo *self, u32 index);
CarDriverParameter *mreplayinfo_driver_parameter(MReplayInfo *self, u32 index, u32 slot);
void r1b_pair_clear_0008b3cc(R1bPair8 *self);
u32 replay_track_reset_buffers_0008d424(R1bReplayTrack *self);
u32 replay_track_reset_limit_0008d44c(R1bReplayTrack *self);
s32 replay_track_limit_state_0008d488(R1bReplayTrack *self);
u8 *replay_track_ghost_buffer_0008d4a0(R1bReplayTrack *self);
u32 replay_buffer_set_flag_11_0008d534(R1bReplayBufferHandle *self);
u32 replay_buffer_flag_a0_0008d568(R1bReplayBufferHandle *self);
u32 display_timer_clear_countdown_0008f230(R1bDisplayTimer *self);
void display_timer_set_callback_0008f244(R1bDisplayTimer *self, void *callback, void *callback_arg);
u32 display_timer_set_field_2c_0008f62c(R1bDisplayTimer *self);
R1bDisplayTimer *display_timer_set_step_ms_0008f638(R1bDisplayRef *self, u32 step_ms);
float display_timer_time_left_0008f6c0(R1bDisplayRef *self);
void display_record_clear_0008fac8(R1bDisplayRecord *self);
R1bGadgetConditionData *gadget_condition_clear_count_0008fd08(R1bGadgetCondition *self);
R1bGadgetUnit *gadget_condition_unit_at_0008fd38(R1bGadgetCondition *self, u32 index);
u32 gadget_condition_serialized_size_0008fdbc(R1bGadgetCondition *self);
u32 r1b_leaf_00090020(void);
R1bGameConditionData *game_condition_clear_0009006c(R1bGameCondition *self);
R1bGameConditionData *game_condition_set_field0_000900f4(R1bGameCondition *self, u32 value);
R1bGameConditionRecord *game_condition_record_00090100(R1bGameCondition *self);
R1bGameConditionRecord *game_condition_record_rw_0009010c(R1bGameCondition *self);
R1bGameConditionState *game_condition_state_0009014c(R1bGameCondition *self);
u32 *game_condition_flags_0009017c(R1bGameCondition *self);
u32 writer_mark_full_00090e10(R1bWriter *self);
void organizer_handler_set_00092cc8(OrganizerHandlerTable *self, u32 index, void *callback);
u32 r1b_handle_tail_init_00092d7c(R1bHandleTail4 *self);
u32 CarDriverParameter__assist_tcs(CarDriverParameter *self);
s32 CarDriverParameter__steering_assist_type(CarDriverParameter *self);
CarDriverParameterData *CarDriverParameter__set_steering_assist_type(CarDriverParameter *self, u32 value_word);
u32 CarDriverParameter__assist_4was(CarDriverParameter *self);
CarDriverParameterData *CarDriverParameter__set_assist_4was(CarDriverParameter *self, u32 value_word);
s32 CarDriverParameter__active_brake_level(CarDriverParameter *self);
CarDriverParameterData *CarDriverParameter__set_active_brake_level(CarDriverParameter *self, u32 value_word);
u32 CarDriverParameter__rta_unadjustable(CarDriverParameter *self);
CarDriverParameterState *CarDriverParameter__set_rta_unadjustable(CarDriverParameter *self, u32 value_word);
u32 CarDriverParameter__academy_flag(CarDriverParameter *self);
CarDriverParameterData *CarDriverParameter__set_academy_flag(CarDriverParameter *self, u32 value_word);
CarDriverParameterState *CarDriverParameter__state(CarDriverParameter *self);
CarDriverParameterData *CarDriverParameter__set_unk_b2(CarDriverParameter *self, u32 value_word);
float r1b_vec3_cross_000956d8(R1bVec3 *out, const R1bVec3 *a, const R1bVec3 *b);
u32 r1b_afterfire_active_00095e34(R1bAfterfireRef *self);
u32 *r1b_indexed_table_set_0009d3f4(R1bIndexedWordTable *self, u32 index, u32 value);
u32 r1b_leaf_0009d978(void);
u32 r1b_leaf_0009f64c(void);
u32 r1b_leaf_000a17f4(void);
s32 CarParameter__team_id(CarParameter *self);
CarParameterData *CarParameter__set_team_id(CarParameter *self, u32 value_word);
CarParameterData *CarParameter__set_race_class_id(CarParameter *self, u32 value_word);

#endif
