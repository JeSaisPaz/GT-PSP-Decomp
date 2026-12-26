/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
/*
 * Gran Turismo PSP (EU UCES01245 v2.00) - R3 unsorted hot_batch rewrites.
 *
 * Shared header for the small functions grouped from the amt911 hot_batch_*
 * translation units (0x136764..0x1d17ac).  The car physics and spec records
 * come from the common R3 header.
 */
#ifndef GT_R3_BATCH_H
#define GT_R3_BATCH_H

#include "../include/gt_types.h"
#include "../include/gt_fpu.h"
#include "../r3_leaves/r3_leaves.h"

static __inline__ __attribute__((unused)) u32 r3b_fbits(float f) { u32 u; __builtin_memcpy(&u, &f, 4); return u; }
static __inline__ __attribute__((unused)) float r3b_bitsf(u32 u) { float f; __builtin_memcpy(&f, &u, 4); return f; }
/* Exact Allegrex FPU semantics shared with runtime/vfpu/fpu_ops.hpp (gt_fpu.h). */
static __inline__ __attribute__((unused)) float r3b_neg(float a) { return gt_fpu_neg(a); }
static __inline__ __attribute__((unused)) float r3b_mul(float a, float b) { return gt_fpu_mul(a, b); }
static __inline__ __attribute__((unused)) float r3b_add(float a, float b) { return gt_fpu_add(a, b); }
static __inline__ __attribute__((unused)) s32 r3b_trunc(float value) { return gt_fpu_trunc_w(value); }

/* One 28-byte row of the drive-mode table at 0x08CF334C. */
typedef struct R3DriveModeRow {
    float threshold_00;            /* +0x00 */
    float field_04;                /* +0x04 */
    union {
        u32 word_08;               /* +0x08 */
        float target_0;            /* +0x08 */
    };
    union {
        u32 word_0C;               /* +0x0c */
        float target_1;            /* +0x0c */
    };
    float value_10;                /* +0x10 */
    union {
        u32 word_14;               /* +0x14 */
        float target_2;            /* +0x14 */
    };
    union {
        u32 word_18;               /* +0x18 */
        float target_3;            /* +0x18 */
    };
} R3DriveModeRow;
_Static_assert(sizeof(R3DriveModeRow) == 0x1c, "R3DriveModeRow size");
_Static_assert(offsetof(R3DriveModeRow, word_08) == 0x08, "R3DriveModeRow word_08");
_Static_assert(offsetof(R3DriveModeRow, word_0C) == 0x0c, "R3DriveModeRow word_0C");
_Static_assert(offsetof(R3DriveModeRow, value_10) == 0x10, "R3DriveModeRow value_10");
_Static_assert(offsetof(R3DriveModeRow, word_14) == 0x14, "R3DriveModeRow word_14");
_Static_assert(offsetof(R3DriveModeRow, word_18) == 0x18, "R3DriveModeRow word_18");

/* Sub-record at spec+0xd8 receiving the drive force values. */
typedef struct R3DriveForces {
    u8 pad_00[0x40];
    float force_40;
    float force_44;
} R3DriveForces;
_Static_assert(sizeof(R3DriveForces) == 0x48, "R3DriveForces size");
_Static_assert(offsetof(R3DriveForces, force_40) == 0x40, "R3DriveForces force_40");
_Static_assert(offsetof(R3DriveForces, force_44) == 0x44, "R3DriveForces force_44");

/* Multi-purpose 0x34-byte ready-state record (halfword +0x30, bytes +0x32/+0x33). */
typedef struct R3ReadyState {
    u8 pad_00[0x30];
    u16 half_30;
    u8 byte_32;
    u8 byte_33;
} R3ReadyState;
_Static_assert(sizeof(R3ReadyState) == 0x34, "R3ReadyState size");
_Static_assert(offsetof(R3ReadyState, half_30) == 0x30, "R3ReadyState half_30");
_Static_assert(offsetof(R3ReadyState, byte_32) == 0x32, "R3ReadyState byte_32");
_Static_assert(offsetof(R3ReadyState, byte_33) == 0x33, "R3ReadyState byte_33");

/* Two-byte output pair of 0x14c714. */
typedef struct R3BytePair {
    u8 first_00;
    u8 second_01;
} R3BytePair;
_Static_assert(sizeof(R3BytePair) == 2, "R3BytePair size");

/* Result record filled by the 0x142710 / 0x14271c / 0x142728 setters. */
typedef struct R3StoreResult {
    u16 half_00;
    u8 byte_02;
    u8 byte_03;
    u32 word_04;
    u32 word_08;
} R3StoreResult;
_Static_assert(sizeof(R3StoreResult) == 0x0c, "R3StoreResult size");
_Static_assert(offsetof(R3StoreResult, byte_02) == 0x02, "R3StoreResult byte_02");
_Static_assert(offsetof(R3StoreResult, byte_03) == 0x03, "R3StoreResult byte_03");
_Static_assert(offsetof(R3StoreResult, word_04) == 0x04, "R3StoreResult word_04");
_Static_assert(offsetof(R3StoreResult, word_08) == 0x08, "R3StoreResult word_08");

/* Eight-word source block copied by 0x141e80. */
typedef struct R3WordBlock {
    u32 words[8];
} R3WordBlock;
_Static_assert(sizeof(R3WordBlock) == 0x20, "R3WordBlock size");

/* 0xd4-byte race group entry cleared by 0x1553b8. */
typedef struct R3CarEntryPacket {
    u8 pad_00[0x7c];
    u32 words_7C[3];
    u32 pad_88;
    u32 words_8C[3];
    u8 pad_98[0x3c];
} R3CarEntryPacket;
_Static_assert(sizeof(R3CarEntryPacket) == 0xd4, "R3CarEntryPacket size");
_Static_assert(offsetof(R3CarEntryPacket, words_7C) == 0x7c, "R3CarEntryPacket words_7C");
_Static_assert(offsetof(R3CarEntryPacket, words_8C) == 0x8c, "R3CarEntryPacket words_8C");

/* Colour source bytes of the 0x08CDE508 table read by 0x14a678. */
typedef struct R3ColorTableSource {
    u8 pad_00[0x139];
    u8 selected_139;
    u8 secondary_13A;
    u8 red0_13B;
    u8 red1_13C;
    u8 green0_13D;
    u8 green1_13E;
    u8 blue0_13F;
    u8 blue1_140;
    u8 pad_141[7];
} R3ColorTableSource;
_Static_assert(sizeof(R3ColorTableSource) == 0x148, "R3ColorTableSource size");
_Static_assert(offsetof(R3ColorTableSource, selected_139) == 0x139, "R3ColorTableSource selected_139");
_Static_assert(offsetof(R3ColorTableSource, secondary_13A) == 0x13a, "R3ColorTableSource secondary_13A");
_Static_assert(offsetof(R3ColorTableSource, red0_13B) == 0x13b, "R3ColorTableSource red0_13B");
_Static_assert(offsetof(R3ColorTableSource, blue1_140) == 0x140, "R3ColorTableSource blue1_140");

/* Six colour floats of the 0x08CF2F14 info block. */
typedef struct R3ColorFloats {
    float red0;
    float red1;
    float green0;
    float green1;
    float blue0;
    float blue1;
} R3ColorFloats;
_Static_assert(sizeof(R3ColorFloats) == 0x18, "R3ColorFloats size");
_Static_assert(offsetof(R3ColorFloats, green0) == 0x08, "R3ColorFloats green0");
_Static_assert(offsetof(R3ColorFloats, blue0) == 0x10, "R3ColorFloats blue0");

/* State flags updated by the 0x161c40 / 0x161c90 store family. */
typedef struct R3BatchFlagObj {
    u8 pad0[0x78];
    float f_78;
    float f_7c;
    u8 pad80[0x60];
    u32 flags_e0;
    u32 flags_e4;
} R3BatchFlagObj;

#ifdef __SIZEOF_POINTER__
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R3BatchFlagObj, f_78) == 0x78, "R3BatchFlagObj f_78");
_Static_assert(offsetof(R3BatchFlagObj, f_7c) == 0x7C, "R3BatchFlagObj f_7c");
_Static_assert(offsetof(R3BatchFlagObj, flags_e0) == 0xE0, "R3BatchFlagObj flags_e0");
_Static_assert(offsetof(R3BatchFlagObj, flags_e4) == 0xE4, "R3BatchFlagObj flags_e4");
#endif
#endif

typedef struct R3GearSwitchState {
    u8 pad_00[6];
    u8 mode_06;
    u8 pad_07;
    u8 gear_08;
    u8 state_09;
} R3GearSwitchState;

typedef struct R3GearSource {
    u8 pad_00[5];
    s8 mode_05;
    u8 pad_06[2];
    u8 gear_08;
    u8 pad_09;
    s8 state_0A;
} R3GearSource;

typedef struct R3GearHolder {
    GT_PTR32(R3RaceGroup) group_00;
    u32 pad_04;
    GT_PTR32(R3GearSwitchState) owner_08;
} R3GearHolder;
_Static_assert(sizeof(R3GearSwitchState) == 0x0a, "R3GearSwitchState size");
_Static_assert(offsetof(R3GearSwitchState, mode_06) == 0x06, "R3GearSwitchState mode_06");
_Static_assert(offsetof(R3GearSwitchState, gear_08) == 0x08, "R3GearSwitchState gear_08");
_Static_assert(offsetof(R3GearSwitchState, state_09) == 0x09, "R3GearSwitchState state_09");
_Static_assert(sizeof(R3GearSource) == 0x0b, "R3GearSource size");
_Static_assert(offsetof(R3GearSource, mode_05) == 0x05, "R3GearSource mode_05");
_Static_assert(offsetof(R3GearSource, gear_08) == 0x08, "R3GearSource gear_08");
_Static_assert(offsetof(R3GearSource, state_0A) == 0x0a, "R3GearSource state_0A");
#if __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(R3GearHolder) == 0x0c, "R3GearHolder size");
_Static_assert(offsetof(R3GearHolder, group_00) == 0x00, "R3GearHolder group_00");
_Static_assert(offsetof(R3GearHolder, owner_08) == 0x08, "R3GearHolder owner_08");
#endif

/* One 24-byte row of the gear table at 0x08CF3440 (source bytes at 0x08CDE1B4). */
typedef struct R3GearTableRow {
    u8 flag_00;                     /* +0x00 */
    u8 pad_01[3];                   /* +0x01..+0x03 */
    float value_04;                 /* +0x04 */
    float value_08;                 /* +0x08 */
    float value_0C;                 /* +0x0c */
    float value_10;                 /* +0x10 */
    float value_14;                 /* +0x14 */
} R3GearTableRow;
_Static_assert(sizeof(R3GearTableRow) == 0x18, "R3GearTableRow size");
_Static_assert(offsetof(R3GearTableRow, value_08) == 0x08, "R3GearTableRow value_08");

/* Flash table bytes at 0x08CDE4F0 (floats at +0, +4, +0xc, +0x10). */
typedef struct R3FlashTable {
    float value_00;                 /* +0x00 */
    float value_04;                 /* +0x04 */
    u8 pad_08[4];                   /* +0x08..+0x0b */
    float value_0C;                 /* +0x0c */
    float value_10;                 /* +0x10 */
} R3FlashTable;
_Static_assert(sizeof(R3FlashTable) == 0x14, "R3FlashTable size");

/* Constructor object written by 0x14a614 (vtable, fields, sub-blocks at +0x64/+0xe0). */
typedef struct R3Obj4a614 {
    GT_PTR32(const void) vtbl_00;            /* +0x00 */
    u32 word_04;                    /* +0x04 */
    u32 word_08;                    /* +0x08 */
    u8 byte_0C;                     /* +0x0c */
    u8 pad_0D[3];                   /* +0x0d..+0x0f */
    u32 word_10;                    /* +0x10 */
    u32 word_14;                    /* +0x14 */
    u32 word_18;                    /* +0x18 */
    u32 word_1C;                    /* +0x1c */
    u32 word_20;                    /* +0x20 */
    u8 pad_24[0x40];                /* +0x24..+0x63 */
    R3CarTuneRecord block_64;       /* +0x64..+0xcf */
    u8 pad_D0[0xc];                 /* +0xd0..+0xdb */
    u32 word_DC;                    /* +0xdc */
    u8 block_E0[8];                 /* +0xe0..+0xe7 */
} R3Obj4a614;
#if __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(R3Obj4a614) == 0xe8, "R3Obj4a614 size");
_Static_assert(offsetof(R3Obj4a614, block_64) == 0x64, "R3Obj4a614 block_64");
_Static_assert(offsetof(R3Obj4a614, word_DC) == 0xdc, "R3Obj4a614 word_DC");
_Static_assert(offsetof(R3Obj4a614, block_E0) == 0xe0, "R3Obj4a614 block_E0");
#endif

/* EBOOT data (ELF VA suffix). */
extern const float r3b_data_004eeec4; /* 0x08CF2EC4 */
extern const float r3b_data_004eeec0; /* 0x08CF2EC0 */
extern u32 r3b_global_004eeea0;       /* 0x08CF2EA0 */
extern float r3b_global_004eee9c;     /* 0x08CF2E9C */
extern const u8 r3b_data_004da696[];  /* 0x08CDE696 */
extern u32 r3b_global_004eef08;      /* 0x08CF2F08 */
extern R3DriveModeRow r3b_data_004ef34c[]; /* 0x08CF334C */
extern const float r3b_data_004ef3cc; /* 0x08CF33CC */
extern const u8 r3b_data_004da234[]; /* 0x08CDE234 */
extern const u8 r3b_data_004da0a0[]; /* 0x08CDE0A0 */
extern const u8 r3b_data_004da70d[]; /* 0x08CDE70D */
extern const u8 r3b_data_004ef650[]; /* 0x08CF3650 */
extern const R3ColorTableSource r3b_data_004da508[]; /* 0x08CDE508 */
extern u32 r3b_global_004eef0c[];   /* 0x08CF2F0C */
extern R3ColorFloats r3b_global_004eef14; /* 0x08CF2F14 */
extern R3GearTableRow r3b_table_004ef440[]; /* 0x08CF3440 gear table */
extern R3FlashTable r3b_table_004da4f0;     /* 0x08CDE4F0 flash table */
extern const u8 r3b_vtable_004c2818[];      /* 0x08CC6818 object vtable */
float r3_fn_0031acfc(float scale);          /* 0x0031ACFC random scale */

void batch_001379c8_byte_pair_step(u8 *high, u8 *low);
void batch_0013c1fc_copy_714_to_718(R3CarHolder *self);
float batch_0013d6b8_speed_from_byte(u32 value);
u32 batch_00140378_half_128_is_202(R3CarSetup *self);
u32 batch_00141630_float_20_nonzero(const R3AllowedTarget *self);
void batch_00141e80_copy_8_words(R3CarHolder *self, const R3WordBlock *source);
u32 batch_00142710_store_half_return_one(R3StoreResult *out, u32 value);
u32 batch_0014271c_store_word4_return_one(R3StoreResult *out, u32 value);
u32 batch_00142728_store_word8_return_one(R3StoreResult *out, u32 value);
float batch_001439ec_power_factor(float x, s32 count);
float batch_00143aa0_division_by_table(R3CarHolder *self);
void batch_00144b54_set_state_bytes(R3DriverInput *self, u32 v16, u32 v17);
void batch_00148cac_clear_global_f08(void);
u32 batch_001492c0_state_map(u32 value);
float batch_0014b130_reciprocal_scaled(u32 value);
void batch_0014c714_set_two_bytes(u32 bit_index, R3BytePair *out);
u32 batch_0014c770_byte13_nonzero(R3GearProfile *self);
float batch_0014e550_scale_clamp(float x);
void batch_0014e5a0_reset_500_fields(R3CarHolder *self);
float batch_00150ab8_table_float_10(R3CarHolder *self);
float batch_00150ae0_global_float(void);
float batch_00150f18_word_784_indexed(R3CarHolder *self, u32 index);
u32 batch_001517ac_owner_74b_bit1(R3CarHolder *self);
s32 batch_001517cc_owner_half_74c(R3CarHolder *self, u32 value);
u32 batch_001548f0_record_byte52_is_six(R3SpecHolderC *self);
float batch_00155344_zero_float(void);
void batch_001553b8_clear_slots_7c_8c(R3CarEntryPacket *self);
u32 batch_00159c6c_global_byte_e234(void);
void batch_0015add8_convert_three_floats(float x, float y, float z, float *out0, float *out1);
u32 batch_0015b158_gear_select(R3CarHolder *self);
void batch_0015b174_copy_vec3(R3CarHolder *self, float *out);
float batch_0013c1ac_blend_two_floats(float x, float y);
void batch_0013d6d4_apply_four_bytes(float *out0, float *out1, float *out2, float *out3, u32 b0, u32 b1, u32 b2, u32 b3);
void batch_0013d750_scale_four_words(float x12, float x13, float *a, float *b, float *c, float *d);
u32 batch_0014c64c_find_signed_byte(u32 value);
float batch_00153ad4_record_progress(float x, R3SpecHolderC *self);
u32 batch_0015bf70_ready_state(R3ReadyState *object);
void batch_00161c40_store_float_78_if_changed(float x, R3BatchFlagObj *object);
void batch_00161c90_store_float_7c_if_changed(float x, R3BatchFlagObj *object);
u32 batch_00161d34_step_float_towards(float x, float y, float *value);
u32 batch_0013c120_turns_from_590(R3CarHolder *self);
u32 batch_00151428_state_compare(R3CarStateSetup *self);
void batch_001542ac_add_scaled_68c(float x, R3CarStateSetup *self);
u32 batch_00161df8_flags_nibbles_update(R3BatchFlagObj *object, u32 mask, s32 mode);
float batch_00173290_word_cell_ec(R3UpdateContext *self, u32 row, u32 col);
u32 batch_00173760_count_nonzero_19c(R3UpdateContext *self);
void batch_00150aec_table_state_update(R3CarHolder *self);
void batch_001382c0_derive_two_flags(const R3CarSetup *source, R3CarSpec *dest);
float batch_001390f4_curve_value(float x, float y, R3CarSpec *self, s32 index);
void batch_0013d978_compute_pair(float input, R3DriveForces *object, const R3SetupByte3 *record, u32 flag);
float batch_0013e4ec_weighted_sum(float x12, float x13, R3CarSpec *spec, const float *a, const float *b, const float *c);
float batch_00145b9c_angle_phase(float x, float *sign_out);
void batch_0014a678_update_color_table(void);
float batch_001384f0_angle_wrap(float *angle);
float batch_00141ef8_weight_balance(R3CarHolder *self, s32 mode);
void batch_001415e0_init_timing_globals(void);
void batch_00143b50_update_byte_77d(float x, R3CarHolder *self);
u32 batch_00149074_mode_is_one(const R3RaceGroup *self);

float leaf_0013891c_steering_term(const R3CarHolder *self, u32 selector);
void leaf_0013a0a4_set_wheel_vectors(R3CarHolder *self);
u32 leaf_0013b010_read_flags(const R3CarHolder *self, u8 *out);
u32 leaf_0013c154_scaled_angle_value(const R3CarHolder *self);
void leaf_0013c20c_store_714_and_copy(R3CarHolder *self, float value);
void leaf_0013c290_copy_gear_state(R3GearHolder *self, const R3GearSource *source);
void leaf_0013cba8_reset_four_slots(R3CarHolder *self);
u32 leaf_001404f8_slot_byte_lookup(const R3CarHolder *self, s32 slot, u32 *out1, u32 *out2);
u64 leaf_001405d8_can_select_kind(R3CarHolder *self, s32 kind);
const u8 *leaf_00140a70_global_ptr(void);
u32 leaf_00142734_store_result_package(R3StoreResult *self, u32 half_value, u32 word4_value, u32 word8_value);
void leaf_001458f4_windowed_callback(R3WindowState *self, u32 second, u32 half, void *fourth, void *fifth);
void leaf_00145a18_slot_limit_check(R3CarSetup *self);
u8 *leaf_00148f78_record_plus_14ac(const R3LeafArray4 *self, u32 index);
u32 leaf_001495f0_clear_slot_used(R3LeafArray4 *world, u32 index);
u32 leaf_00149934_slot_class(const R3LeafArray4 *self, u32 index);
void leaf_0014b438_init_fraction_table(void);
void leaf_00150f2c_init_heat_table(void);
float leaf_00151140_blend_field_ac(R3CarHolder *self, u32 index, float t);
u64 leaf_001511bc_load_wheel_pair(const R3CarHolder *self, u32 index);
u32 leaf_001513a8_gear_selector_value(R3CarHolder *self);
float leaf_001516f4_owner_validate_and_reset(R3CarHolder *self);
u64 leaf_001517fc_read_half_74c_if_flag(R3CarHolder *self);
void leaf_0014d8f4_store_half_00(R3HalfPair *self, u32 value);
void leaf_0014d904_store_half_02(R3HalfPair *self, u32 value);
void leaf_0014d914_set_both_halves(R3HalfPair *self);
float leaf_0014b1a0_table_value(u32 index_in);
u32 leaf_0014c688_remap_two_bytes(R3Pair168 *self);
u32 leaf_00140388_remap_value(u32 value_in, u32 low_in, u32 high_in, u32 step);
float leaf_00143a30_value_from_state(R3StateA30 *self);
float leaf_00143ba4_clamp_ratio(R3CarHolder *self);
float leaf_00143c04_clamp_subtract(R3CarHolder *self, float x);
float leaf_00143c74_add_clamp(R3CarHolder *self, float x);
u32 batch_00154354_init_gear_table(void);
void batch_00157c94_init_flash_table(void);
float batch_00143ad8_ratio_from_steer(R3CarHolder *self);
s32 batch_00145e8c_roll_value(R3CarHolder *self);
float batch_001460dc_gear_scale(R3CarHolder *self);
u32 batch_0014a614_init_object(R3Obj4a614 *self);
u32 batch_0014e400_route_code(float x, float y, float z, s32 flag);
float batch_0014807c_grid_value(R3GridObject *self, s32 level_in, u32 index);
void leaf_00148cc4_init_object(R3Obj4a614 *self);
void leaf_00148eb8_destroy_object(R3Obj4a614 *self);
float leaf_00145d40_gear_value(R3CarHolder *self);
void leaf_001507a0_update_wheel_pair(R3CarHolder *self);
float leaf_00146520_wheel_slip_total(R3CarHolder *self);
void leaf_001465bc_scale_owner(R3CarHolder *self);

#endif
