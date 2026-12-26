/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
/*
 * Gran Turismo PSP (EU UCES01245 v2.00) - remaining R3 unsorted hot_batch/new_batch
 * helpers (0x136764..0x15ffff).
 */
#ifndef GT_R3_ROWS_H
#define GT_R3_ROWS_H

#include "../include/gt_types.h"
#include "../r3_leaves/r3_leaves.h"
#include "../r3_batch/r3_batch.h"

/* Two-axis curve builder inputs (0x136854 / 0x1368d8). */
typedef struct R3CurveAxes_00136854 {
    float x_000[4];                /* +0x00 x samples */
    float y_010[4];                /* +0x10 y samples */
    u8 tail_020[0x40];             /* +0x20 shared builder result */
} R3CurveAxes_00136854;
_Static_assert(offsetof(R3CurveAxes_00136854, y_010) == 0x10, "R3CurveAxes_00136854 y_010");
_Static_assert(offsetof(R3CurveAxes_00136854, tail_020) == 0x20, "R3CurveAxes_00136854 tail_020");

typedef struct R3CurveSource_00136854 {
    u8 pad_00[1];                  /* +0x00 */
    u8 count_01;                   /* +0x01 sample count */
    u8 pad_02[2];                  /* +0x02..+0x03 */
    u8 x_04[4];                    /* +0x04..+0x07 x bytes */
    u8 y_08[4];                    /* +0x08..+0x0b y bytes */
    u8 pad_0C[0x14];               /* +0x0c..+0x1f */
} R3CurveSource_00136854;
_Static_assert(offsetof(R3CurveSource_00136854, count_01) == 0x01, "R3CurveSource_00136854 count_01");
_Static_assert(offsetof(R3CurveSource_00136854, y_08) == 0x08, "R3CurveSource_00136854 y_08");

typedef struct R3CurveAxes_001368d8 {
    u8 pad_00[0x2c];               /* +0x00..+0x2b */
    float x_02C[8];                /* +0x2c x samples */
    float y_04C[8];                /* +0x4c y/z samples */
    u8 tail_06C[0x40];             /* +0x6c shared builder result */
} R3CurveAxes_001368d8;
_Static_assert(offsetof(R3CurveAxes_001368d8, x_02C) == 0x2c, "R3CurveAxes_001368d8 x_02C");
_Static_assert(offsetof(R3CurveAxes_001368d8, y_04C) == 0x4c, "R3CurveAxes_001368d8 y_04C");
_Static_assert(offsetof(R3CurveAxes_001368d8, tail_06C) == 0x6c, "R3CurveAxes_001368d8 tail_06C");

typedef struct R3CurveSource_001368d8 {
    u8 pad_00[2];                  /* +0x00..+0x01 */
    u8 first_02;                   /* +0x02 mirrored count */
    u8 second_03;                  /* +0x03 forward count */
    u8 pad_04[8];                  /* +0x04..+0x0b */
    u8 xback_0C[4];                /* +0x0c..+0x0f mirrored x bytes */
    u8 yback_10[4];                /* +0x10..+0x13 mirrored y bytes */
    u8 xfwd_14[4];                 /* +0x14..+0x17 forward x bytes */
    u8 zfwd_18[8];                 /* +0x18..+0x1f forward z bytes */
} R3CurveSource_001368d8;
_Static_assert(offsetof(R3CurveSource_001368d8, first_02) == 0x02, "R3CurveSource_001368d8 first_02");
_Static_assert(offsetof(R3CurveSource_001368d8, xback_0C) == 0x0c, "R3CurveSource_001368d8 xback_0C");
_Static_assert(offsetof(R3CurveSource_001368d8, zfwd_18) == 0x18, "R3CurveSource_001368d8 zfwd_18");

/* Generic object with two accessed bytes (0x13c218 / 0x13c52c). */
typedef struct R3ParamArg_0013c218 {
    u8 pad_00[1];                  /* +0x00 */
    s8 value_01;                   /* +0x01 source mode byte */
    u8 pad_02[9];                  /* +0x02..+0x0a */
    s8 flag_0B;                    /* +0x0b activity flag */
    u8 pad_0C[0x14];               /* +0x0c..+0x1f */
} R3ParamArg_0013c218;
_Static_assert(offsetof(R3ParamArg_0013c218, value_01) == 0x01, "R3ParamArg_0013c218 value_01");
_Static_assert(offsetof(R3ParamArg_0013c218, flag_0B) == 0x0b, "R3ParamArg_0013c218 flag_0B");

typedef struct R3ParamArg_0013c52c {
    u8 pad_00[4];                  /* +0x00..+0x03 */
    s8 kind_04;                    /* +0x04 signed kind */
    u8 pad_05[8];                  /* +0x05..+0x0c */
    u8 value_0D;                   /* +0x0d copied byte */
    u8 pad_0E[0x12];               /* +0x0e..+0x1f */
} R3ParamArg_0013c52c;
_Static_assert(offsetof(R3ParamArg_0013c52c, kind_04) == 0x04, "R3ParamArg_0013c52c kind_04");
_Static_assert(offsetof(R3ParamArg_0013c52c, value_0D) == 0x0d, "R3ParamArg_0013c52c value_0D");

/* Short curve header: signed count, then key and value float pointers (0x1427ac / 0x142b38). */
typedef struct R3CurveHeader {
    s16 count_00;                  /* +0x00 number of points */
    s16 pad_02;                    /* +0x02 */
    GT_PTR32(const float) keys_04;          /* +0x04 key pointer */
    GT_PTR32(const float) values_08;        /* +0x08 value pointer */
} R3CurveHeader;
#if GT_GUEST_LAYOUT
_Static_assert(sizeof(R3CurveHeader) == 0x0c, "R3CurveHeader size");
_Static_assert(offsetof(R3CurveHeader, keys_04) == 0x04, "R3CurveHeader keys_04");
_Static_assert(offsetof(R3CurveHeader, values_08) == 0x08, "R3CurveHeader values_08");

#endif

/* Short curve with values first, keys second (0x142b38). */
typedef struct R3CurveHeaderSwap {
    s16 count_00;                  /* +0x00 number of points */
    s16 pad_02;                    /* +0x02 */
    GT_PTR32(const float) values_04;        /* +0x04 value pointer */
    GT_PTR32(const float) keys_08;          /* +0x08 key pointer */
} R3CurveHeaderSwap;
#if GT_GUEST_LAYOUT
_Static_assert(sizeof(R3CurveHeaderSwap) == 0x0c, "R3CurveHeaderSwap size");
_Static_assert(offsetof(R3CurveHeaderSwap, keys_08) == 0x08, "R3CurveHeaderSwap keys_08");

#endif

/* Object holding a sign-extended halfword base and a float scale (0x147fa0). */
typedef struct R3HalfBaseObject {
    s16 base_00;                   /* +0x00 signed halfword index */
    u8 pad_02[6];                  /* +0x02..+0x07 */
    float values_08[50];           /* +0x08..+0xcf indexed floats */
    float scale_D0;                /* +0xd0 scale float */
    u8 rest_D4[0x2c];              /* +0xd4..+0xff */
} R3HalfBaseObject;
_Static_assert(offsetof(R3HalfBaseObject, base_00) == 0x00, "R3HalfBaseObject base_00");
_Static_assert(offsetof(R3HalfBaseObject, values_08) == 0x08, "R3HalfBaseObject values_08");
_Static_assert(offsetof(R3HalfBaseObject, scale_D0) == 0xd0, "R3HalfBaseObject scale_D0");

/* Ramp table at 0x08CDE508 indexed by the caller's 0/1 selector (0x145b04). */
typedef struct R3RampTable {
    u8 pad_000[0x0c];              /* +0x00..+0x0b */
    u8 pair_a_0C[2];               /* +0x0c..+0x0d */
    u8 pad_00E[3];                 /* +0x0e..+0x10 */
    u8 single_11;                  /* +0x11 */
    u8 pair_b_12[2];               /* +0x12..+0x13 */
    u8 pad_014[3];                 /* +0x14..+0x16 */
    u8 single_17;                  /* +0x17 */
    u8 pair_c_18[2];               /* +0x18..+0x19 */
    u8 pad_01A[3];                 /* +0x1a..+0x1c */
    u8 single_1D;                  /* +0x1d */
    u8 tenths_1E;                  /* +0x1e */
    u8 percent_1F;                 /* +0x1f */
    u8 reciprocal_20[2];           /* +0x20..+0x21 */
    u8 permille_22;                /* +0x22 */
    u8 rows_23;                    /* +0x23 */
    u8 speed_low_24[8];            /* +0x24..+0x2b */
    u8 speed_high_2C[8];           /* +0x2c..+0x33 */
    u8 hundredths_34;              /* +0x34 */
    u8 pad_035[3];                 /* +0x35..+0x37 */
    u8 pair_low_38[24];            /* +0x38..+0x4f */
    u8 pair_high_50[24];           /* +0x50..+0x67 */
    u8 gate_68[24];                /* +0x68..+0x7f */
    s16 half_80[24];               /* +0x80..+0xaf */
    u8 speed_B0[24];               /* +0xb0..+0xc7 */
    u8 flag_C8[24];                /* +0xc8..+0xdf */
    u8 flag_E0[24];                /* +0xe0..+0xf7 */
    u8 pad_0F8[0x0a];              /* +0xf8..+0x101 */
    u8 enabled_102[2];             /* +0x102..+0x103 */
    u8 floor_104[2];               /* +0x104..+0x105 */
    u8 span_106[2];                /* +0x106..+0x107 */
    u8 rest_108[0x58];             /* +0x108..+0x15f */
} R3RampTable;
_Static_assert(offsetof(R3RampTable, pair_a_0C) == 0x0c, "R3RampTable pair_a_0C");
_Static_assert(offsetof(R3RampTable, hundredths_34) == 0x34, "R3RampTable hundredths_34");
_Static_assert(offsetof(R3RampTable, pair_low_38) == 0x38, "R3RampTable pair_low_38");
_Static_assert(offsetof(R3RampTable, half_80) == 0x80, "R3RampTable half_80");
_Static_assert(offsetof(R3RampTable, enabled_102) == 0x102, "R3RampTable enabled_102");
_Static_assert(offsetof(R3RampTable, floor_104) == 0x104, "R3RampTable floor_104");
_Static_assert(offsetof(R3RampTable, span_106) == 0x106, "R3RampTable span_106");

/* 13-float row of the speed/grip table at 0x08CF2990 (stride 52). */
typedef struct R3GripRow {
    float f_00;                    /* +0x00 scaling factor */
    float f_04;                    /* +0x04 low breakpoint */
    float f_08;                    /* +0x08 high breakpoint */
    float f_0C;                    /* +0x0c low value */
    float f_10;                    /* +0x10 high value */
    float f_14;                    /* +0x14 upper cap */
    float f_18;                    /* +0x18 damping factor */
    float f_1C;                    /* +0x1c second scaling factor */
    float f_20;                    /* +0x20 second low breakpoint */
    float f_24;                    /* +0x24 second high breakpoint */
    float f_28;                    /* +0x28 second low value */
    float f_2C;                    /* +0x2c second high value */
    float f_30;                    /* +0x30 second cap */
} R3GripRow;
_Static_assert(sizeof(R3GripRow) == 0x34, "R3GripRow size");
_Static_assert(offsetof(R3GripRow, f_1C) == 0x1c, "R3GripRow f_1C");
_Static_assert(offsetof(R3GripRow, f_30) == 0x30, "R3GripRow f_30");

/* Live level table initialized by 0x137a0c and read by 0x137cdc (0x08CF2A14). */
typedef struct R3LevelScales {
    float base_00;                 /* +0x00 overall scale */
    float begin_04;                /* +0x04 speed breakpoint */
    float low_08;                  /* +0x08 value at breakpoint */
    float high_0C;                 /* +0x0c upper speed breakpoint */
    float top_10;                  /* +0x10 value above breakpoint */
} R3LevelScales;
_Static_assert(sizeof(R3LevelScales) == 0x14, "R3LevelScales size");
_Static_assert(offsetof(R3LevelScales, begin_04) == 0x04, "R3LevelScales begin_04");
_Static_assert(offsetof(R3LevelScales, top_10) == 0x10, "R3LevelScales top_10");

/* One 16-byte row in the level block at 0x08CDDEF8. */
typedef struct R3LevelRow {
    u8 pad_00[2];                  /* +0x00..+0x01 */
    u8 pair_a_02;                  /* +0x02 */
    u8 pair_b_03;                  /* +0x03 */
    u8 pad_04[6];                  /* +0x04..+0x09 */
    u8 edge_a_0A;                  /* +0x0a */
    u8 edge_b_0B;                  /* +0x0b */
    u8 pad_0C[4];                  /* +0x0c..+0x0f */
} R3LevelRow;
_Static_assert(sizeof(R3LevelRow) == 0x10, "R3LevelRow size");
_Static_assert(offsetof(R3LevelRow, pair_a_02) == 0x02, "R3LevelRow pair_a_02");
_Static_assert(offsetof(R3LevelRow, edge_a_0A) == 0x0a, "R3LevelRow edge_a_0A");

typedef struct R3LevelBlock {
    u8 pad_00[2];                  /* +0x00..+0x01 */
    u8 flag_02;                    /* +0x02 */
    u8 pad_03[8];                  /* +0x03..+0x0a */
    u8 pair_a_0B;                  /* +0x0b */
    u8 pair_b_0C;                  /* +0x0c */
    u8 pad_0D[3];                  /* +0x0d..+0x0f */
    R3LevelRow rows[2];            /* +0x10..+0x2f */
    u8 pad_30[4];                  /* +0x30..+0x33 */
    u8 value_34;                   /* +0x34 */
    u8 value_35;                   /* +0x35 */
    u8 value_36;                   /* +0x36 */
    u8 value_37;                   /* +0x37 */
    u8 value_38;                   /* +0x38 */
    u8 pad_39[3];                  /* +0x39..+0x3b */
} R3LevelBlock;
_Static_assert(offsetof(R3LevelBlock, flag_02) == 0x02, "R3LevelBlock flag_02");
_Static_assert(offsetof(R3LevelBlock, pair_a_0B) == 0x0b, "R3LevelBlock pair_a_0B");
_Static_assert(offsetof(R3LevelBlock, rows) == 0x10, "R3LevelBlock rows");
_Static_assert(offsetof(R3LevelBlock, value_34) == 0x34, "R3LevelBlock value_34");
_Static_assert(offsetof(R3LevelBlock, value_38) == 0x38, "R3LevelBlock value_38");

/* Velocity sample returned by 0x1514a8. */
typedef struct R3VelocitySample {
    u8 pad_00[0x0c];               /* +0x00..+0x0b */
    float value_0C;                /* +0x0c */
    float value_10;                /* +0x10 */
} R3VelocitySample;
_Static_assert(offsetof(R3VelocitySample, value_0C) == 0x0c, "R3VelocitySample value_0C");
_Static_assert(offsetof(R3VelocitySample, value_10) == 0x10, "R3VelocitySample value_10");

/* Table handed to 0x15be28 / 0x15be5c (fields written at +0x3a8..+0x3c8). */
typedef struct R3SetupTable {
    u8 pad_00[0x3a8];              /* +0x00..+0x3a7 */
    float value_3A8;               /* +0x3a8 */
    float value_3AC;               /* +0x3ac */
    float value_3B0;               /* +0x3b0 */
    float value_3B4;               /* +0x3b4 */
    union {
        struct {
            float value_3B8;       /* +0x3b8 */
            float value_3BC;       /* +0x3bc */
        };
        float values_3B8[2];       /* +0x3b8..+0x3bf */
    };
    union {
        struct {
            float value_3C0;       /* +0x3c0 */
            float value_3C4;       /* +0x3c4 */
        };
        float values_3C0[2];       /* +0x3c0..+0x3c7 */
    };
    float value_3C8;               /* +0x3c8 */
} R3SetupTable;
_Static_assert(offsetof(R3SetupTable, value_3A8) == 0x3a8, "R3SetupTable value_3A8");
_Static_assert(offsetof(R3SetupTable, value_3C8) == 0x3c8, "R3SetupTable value_3C8");

/* Mutex object at +0x40 of the locked context used by 0x15e5e0. */
typedef struct R3Mutex {
    u32 words_00[16];              /* +0x00..+0x3f */
} R3Mutex;

/* Inline object at +0x08 of the locked context used by 0x15e5e0. */
typedef struct R3LockedData {
    u32 words_00[13];              /* +0x00..+0x33 */
    u32 value_34;                  /* +0x34 */
} R3LockedData;

typedef struct R3LockedContext {
    u32 words_00[2];               /* +0x00..+0x07 */
    R3LockedData data_08;          /* +0x08..+0x3f */
    R3Mutex lock_40;               /* +0x40..+0x7f */
} R3LockedContext;
_Static_assert(offsetof(R3LockedContext, data_08) == 0x08, "R3LockedContext data_08");
_Static_assert(offsetof(R3LockedContext, lock_40) == 0x40, "R3LockedContext lock_40");

/* Ring state sampled by 0x154c18 (+0x24 result, 12 words at +0x2c, count at +0x5c). */
typedef struct R3RingState {
    u8 pad_00[0x24];               /* +0x00..+0x23 */
    u32 value_24;                  /* +0x24 */
    u8 pad_28[4];                  /* +0x28..+0x2b */
    u32 ring_2C[12];               /* +0x2c..+0x5b */
    s32 count_5C;                  /* +0x5c */
} R3RingState;
_Static_assert(offsetof(R3RingState, value_24) == 0x24, "R3RingState value_24");
_Static_assert(offsetof(R3RingState, ring_2C) == 0x2c, "R3RingState ring_2C");
_Static_assert(offsetof(R3RingState, count_5C) == 0x5c, "R3RingState count_5C");

/* Rate table builder inputs and output (0x14d1bc). */
typedef struct R3RateSourceA {
    u8 pad_00[0x10];               /* +0x00..+0x0f */
    u8 count_10;                   /* +0x10 */
    u8 pad_11[0x25];               /* +0x11..+0x35 */
    u16 halfwords_36[16];          /* +0x36..+0x55 */
    u8 pad_56[0x2a];               /* +0x56..+0x7f */
    float ratios_80[16];           /* +0x80..+0xbf */
} R3RateSourceA;
_Static_assert(offsetof(R3RateSourceA, count_10) == 0x10, "R3RateSourceA count_10");
_Static_assert(offsetof(R3RateSourceA, halfwords_36) == 0x36, "R3RateSourceA halfwords_36");
_Static_assert(offsetof(R3RateSourceA, ratios_80) == 0x80, "R3RateSourceA ratios_80");

typedef struct R3RateSourceB {
    u8 pad_00[0xcc];               /* +0x00..+0xcb */
    u16 value_CC;                  /* +0xcc */
    u16 value_CE;                  /* +0xce */
} R3RateSourceB;
_Static_assert(offsetof(R3RateSourceB, value_CC) == 0xcc, "R3RateSourceB value_CC");
_Static_assert(offsetof(R3RateSourceB, value_CE) == 0xce, "R3RateSourceB value_CE");

typedef struct R3RateOutput {
    u32 count_00;                  /* +0x00 */
    u16 speeds_04[10];             /* +0x04..+0x17 */
    u16 speeds_18[10];             /* +0x18..+0x2b */
    float ratios_2C[10];           /* +0x2c..+0x53 */
    float ratios_54[10];           /* +0x54..+0x7b */
} R3RateOutput;

/* Pose track record at race sub-record +0 (returned by 0x155180). */
typedef struct R3PoseRecord {
    u8 pad_00[4];                  /* +0x00..+0x03 */
    s32 word_04;                   /* +0x04 */
    u8 pad_08[3];                  /* +0x08..+0x0a */
    u8 byte_0B;                    /* +0x0b */
    float value_0C;                /* +0x0c */
    float value_10;                /* +0x10 */
    float value_14;                /* +0x14 */
    u8 pad_18[8];                  /* +0x18..+0x1f */
    float value_20;                /* +0x20 */
    u8 pad_24[0x14];               /* +0x24..+0x37 */
    u32 word_38;                   /* +0x38 */
    u32 word_3C;                   /* +0x3c */
    u8 pad_40[3];                  /* +0x40..+0x42 */
    u8 byte_43;                    /* +0x43 */
    u8 pad_44[0x2c];               /* +0x44..+0x6f */
    s32 word_70;                   /* +0x70 */
    s8 byte_74;                    /* +0x74 */
    s8 byte_75;                    /* +0x75 */
    u8 byte_76;                    /* +0x76 */
    s8 byte_77;                    /* +0x77 */
    u8 pad_78[0x24];               /* +0x78..+0x9b */
    s32 word_9C;                   /* +0x9c */
    s32 word_A0;                   /* +0xa0 */
    s32 word_A4;                   /* +0xa4 */
    u8 pad_A8[0x24];               /* +0xa8..+0xcb */
    s32 word_CC;                   /* +0xcc */
} R3PoseRecord;
_Static_assert(offsetof(R3PoseRecord, word_04) == 0x04, "R3PoseRecord word_04");
_Static_assert(offsetof(R3PoseRecord, byte_0B) == 0x0b, "R3PoseRecord byte_0B");
_Static_assert(offsetof(R3PoseRecord, value_0C) == 0x0c, "R3PoseRecord value_0C");
_Static_assert(offsetof(R3PoseRecord, value_20) == 0x20, "R3PoseRecord word_20");
_Static_assert(offsetof(R3PoseRecord, word_38) == 0x38, "R3PoseRecord word_38");
_Static_assert(offsetof(R3PoseRecord, word_3C) == 0x3c, "R3PoseRecord word_3C");
_Static_assert(offsetof(R3PoseRecord, byte_43) == 0x43, "R3PoseRecord byte_43");
_Static_assert(offsetof(R3PoseRecord, word_70) == 0x70, "R3PoseRecord word_70");
_Static_assert(offsetof(R3PoseRecord, byte_74) == 0x74, "R3PoseRecord byte_74");
_Static_assert(offsetof(R3PoseRecord, byte_76) == 0x76, "R3PoseRecord byte_76");
_Static_assert(offsetof(R3PoseRecord, word_9C) == 0x9c, "R3PoseRecord word_9C");
_Static_assert(offsetof(R3PoseRecord, word_A0) == 0xa0, "R3PoseRecord word_A0");
_Static_assert(offsetof(R3PoseRecord, word_A4) == 0xa4, "R3PoseRecord word_A4");
_Static_assert(offsetof(R3PoseRecord, word_CC) == 0xcc, "R3PoseRecord word_CC");

/* Pose sample (0x34 bytes at frame+0x28 / frame+0x5c). */
typedef struct R3PoseSample {
    s32 word_00;                   /* +0x00 */
    u8 bytes_04[4];                /* +0x04..+0x07 */
    float values_08[4];            /* +0x08..+0x17 */
    float value_18;                /* +0x18 */
    float value_1C;                /* +0x1c */
    float value_20;                /* +0x20 */
    float value_24;                /* +0x24 */
    float value_28;                /* +0x28 */
    s16 half_2C;                   /* +0x2c */
    s16 half_2E;                   /* +0x2e */
    u16 half_30;                   /* +0x30 */
    s8 byte_32;                    /* +0x32 */
    u8 pad_33;                     /* +0x33 */
} R3PoseSample;
_Static_assert(sizeof(R3PoseSample) == 0x34, "R3PoseSample size");
_Static_assert(offsetof(R3PoseSample, bytes_04) == 0x04, "R3PoseSample bytes_04");
_Static_assert(offsetof(R3PoseSample, value_18) == 0x18, "R3PoseSample value_18");
_Static_assert(offsetof(R3PoseSample, value_28) == 0x28, "R3PoseSample value_28");
_Static_assert(offsetof(R3PoseSample, half_2C) == 0x2c, "R3PoseSample half_2C");
_Static_assert(offsetof(R3PoseSample, half_30) == 0x30, "R3PoseSample half_30");
_Static_assert(offsetof(R3PoseSample, byte_32) == 0x32, "R3PoseSample byte_32");

typedef struct R3PoseFrame {
    float f_f0;                    /* +0x00 */
    float f_ec;                    /* +0x04 */
    float f_e8;                    /* +0x08 */
    float f_e4;                    /* +0x0c */
    float f_e0[6];                 /* +0x10..+0x27 */
    R3PoseSample pose_a;           /* +0x28..+0x5b */
    union {
        R3PoseSample pose_b;       /* +0x5c..+0x8f */
        struct {
            float point_x;         /* +0x5c */
            float point_y;         /* +0x60 */
            float point_z;         /* +0x64 */
        } point;
    };
} R3PoseFrame;
_Static_assert(offsetof(R3PoseFrame, pose_a) == 0x28, "R3PoseFrame pose_a");
_Static_assert(offsetof(R3PoseFrame, pose_b) == 0x5c, "R3PoseFrame pose_b");
_Static_assert(sizeof(R3PoseFrame) == 0x90, "R3PoseFrame size");

typedef struct R3PoseHolder R3PoseHolder;
typedef u32 (*GtFn_R3PoseHolderVtable_method_14)(R3PoseHolder *, u32, void *, float *, float *);
typedef struct R3PoseHolderVtable {
    u8 pad_00[0x14];               /* +0x00..+0x13 */
    GT_FNPTR32(GtFn_R3PoseHolderVtable_method_14) method_14;
} R3PoseHolderVtable;
struct R3PoseHolder {
    GT_PTR32(const R3PoseHolderVtable) vtbl_00; /* +0x00 */
};
typedef struct R3PoseGroupView {
    u8 pad_00[0x10];               /* +0x00..+0x0f */
    GT_PTR32(R3PoseHolder) holder_10;       /* +0x10 */
} R3PoseGroupView;
_Static_assert(offsetof(R3RateOutput, speeds_04) == 0x04, "R3RateOutput speeds_04");
_Static_assert(offsetof(R3RateOutput, speeds_18) == 0x18, "R3RateOutput speeds_18");
_Static_assert(offsetof(R3RateOutput, ratios_2C) == 0x2c, "R3RateOutput ratios_2C");
_Static_assert(offsetof(R3RateOutput, ratios_54) == 0x54, "R3RateOutput ratios_54");

/* -------------------------------------------------------------------------- */
/* EBOOT data referenced by address                                            */
/* -------------------------------------------------------------------------- */
extern float r3_rows_table_004eeab0[];       /* 0x08CF2AB0 level ratios */
extern float r3_rows_table_004eeb2c[];       /* 0x08CF2B2C grip factors */
extern float r3_rows_table_004eeb5c[];       /* 0x08CF2B5C grip factors */
extern float r3_rows_table_004eeb8c[];       /* 0x08CF2B8C replacement values */
extern float r3_rows_table_004eebbc[];       /* 0x08CF2BBC replacement values */
extern const u8 r3_rows_data_004eeb28;       /* 0x08CF2B28 override flag */
extern u8 r3_rows_data_004eeae0[];          /* 0x08CF2AE0 */
extern u8 r3_rows_data_004eeae8[];          /* 0x08CF2AE8 */
extern u8 r3_rows_data_004eeaf0[];          /* 0x08CF2AF0 */
extern u32 r3_rows_data_004eeaf8;            /* 0x08CF2AF8 zero word */
extern float r3_rows_data_004eeafc[];      /* 0x08CF2AFC ratio table */
extern u32 r3_rows_global_0056550c;          /* 0x08D6950C scale flag */
extern const R3RampTable r3_rows_table_004da508; /* 0x08CDE508 ramp table base */
extern const u8 r3_rows_data_004da690;       /* 0x08CDE690 half-index scaling flag */
extern const u8 r3_rows_data_004da666;       /* 0x08CDE666 high-gear midpoint flag */
extern const float r3_rows_data_004ef554;    /* 0x08CF3554 lane gain */
extern const float r3_rows_data_004ef558;    /* 0x08CF3558 lane limit */
extern const float r3_rows_data_004ef55c;    /* 0x08CF355C reach */
extern const float r3_rows_data_004ef560;    /* 0x08CF3560 spring limit */
extern const float r3_rows_data_004ef564;    /* 0x08CF3564 spring gain */
extern const float r3_rows_data_004ef568;    /* 0x08CF3568 clamp */
extern const float r3_rows_data_004ef56c;    /* 0x08CF356C drift gain */
extern const float r3_rows_data_004ef57c;    /* 0x08CF357C gain A */
extern const float r3_rows_data_004ef580;    /* 0x08CF3580 gain B */
extern const float r3_rows_data_004ef584;    /* 0x08CF3584 gain B2 */
extern const float r3_rows_data_004ef594;    /* 0x08CF3594 gain C */
extern const float r3_rows_data_004ef598;    /* 0x08CF3598 gain D */
extern const float r3_rows_data_004ef59c;    /* 0x08CF359C gain E */
extern const u8 r3_rows_data_004da1f6;       /* 0x08CDE1F6 lane cap */
extern const u8 r3_rows_data_004da1f8;       /* 0x08CDE1F8 blend mode */
extern const u8 r3_rows_data_004da1f9;       /* 0x08CDE1F9 span */
extern const u8 r3_rows_data_004da201;       /* 0x08CDE201 range gate */
extern const u8 r3_rows_data_004da202;       /* 0x08CDE202 extra lane */
extern const u8 r3_rows_data_004da203;       /* 0x08CDE203 offset lane */
extern const u8 r3_rows_data_004da214;       /* 0x08CDE214 positive gate */
extern const u8 r3_rows_data_004da215;       /* 0x08CDE215 negative gate */
extern const u8 r3_rows_data_004da216;       /* 0x08CDE216 spring gate */
extern const u8 r3_rows_data_004da217;       /* 0x08CDE217 drift gate */
extern const u8 r3_rows_data_004da0c8[];     /* 0x08CDE0C8 LSD model */
extern const u8 r3_rows_data_004da0cc[];     /* 0x08CDE0CC one-way flag */
extern const u8 r3_rows_data_004eef84[];     /* 0x08CF2F84 LSD one-way enable */
extern const float r3_rows_data_004da0a8[];  /* 0x08CDE0A8 LSD scale A */
extern const float r3_rows_data_004da0b0[];  /* 0x08CDE0B0 LSD scale B */
extern const float r3_rows_data_004da0b8[];  /* 0x08CDE0B8 LSD floor */
extern const float r3_rows_data_004da0c0;    /* 0x08CDE0C0 LSD threshold */
extern const R3GripRow r3_rows_table_004ee990[]; /* 0x08CF2990 speed/grip rows */
extern R3LevelBlock r3_rows_block_004d9ef8;  /* 0x08CDDEF8 level block */
extern R3LevelScales r3_rows_scales_004eea14; /* 0x08CF2A14 level scales */
extern u16 r3_rows_half_004d9f3c;            /* 0x08CDDF3C gear count */
extern u32 r3_rows_state_004eea4c;           /* 0x08CF2A4C cleared state */
extern float r3_rows_table_004eea50[];       /* 0x08CF2A50 gear speeds */
extern u32 r3_rows_state_004eea7c;           /* 0x08CF2A7C cleared state */
extern float r3_rows_table_004eea80[];       /* 0x08CF2A80 gear loads */
extern u8 r3_rows_flag_004eeaac;             /* 0x08CF2AAC gear table done */
extern const u8 r3_rows_data_004da656;       /* 0x08CDE656 enabled flag */
extern const u8 r3_rows_data_004da659[];     /* 0x08CDE659 byte table */
extern float r3_rows_table_004eea28[];      /* 0x08CF2A28 divided low bytes */
extern float r3_rows_table_004eea30[];      /* 0x08CF2A30 scaled high bytes */
extern float r3_rows_table_004eea38[];      /* 0x08CF2A38 divided mid bytes */
extern float r3_rows_table_004eea40[];      /* 0x08CF2A40 scaled low bytes */
extern u8 r3_rows_flag_004eea48;             /* 0x08CF2A48 table active flag */
extern const R3GearTableRow r3_rows_table_004ef440[]; /* 0x08CF3440 gear table */
extern const u8 r3_rows_data_004da0e8[];     /* 0x08CDE0E8 tyre flag table */
extern const u8 r3_rows_data_004da66f;       /* 0x08CDE66F angle scale byte */
extern const float r3_rows_data_004eeef8;    /* 0x08CF2EF8 rate scale */
extern const float r3_rows_data_004eeefc;    /* 0x08CF2EFC limit factor */
extern const float r3_rows_data_004eef00;    /* 0x08CF2F00 target factor */
extern const float r3_rows_data_004eef04;    /* 0x08CF2F04 target count base */

/* Drive-mode source table at 0x08CDE160 (six 8-byte rows plus three trailing bytes). */
typedef struct R3DriveModeSourceRow {
    u8 speed0_00;                  /* +0x00 */
    u8 speed1_01;                  /* +0x01 */
    u8 rate2_02;                   /* +0x02 */
    s8 angle_03;                   /* +0x03 signed angle byte */
    u8 pad_04;                     /* +0x04 */
    u8 share_05;                   /* +0x05 */
    u8 rate5_06;                   /* +0x06 */
    u8 rate6_07;                   /* +0x07 */
} R3DriveModeSourceRow;
_Static_assert(sizeof(R3DriveModeSourceRow) == 8, "R3DriveModeSourceRow size");
typedef struct R3DriveModeSource {
    R3DriveModeSourceRow rows[6];  /* +0x00..+0x2f */
    u8 rate2_30;                   /* +0x30 */
    u8 angle_31;                   /* +0x31 */
    u8 rate2_32;                   /* +0x32 */
} R3DriveModeSource;
_Static_assert(offsetof(R3DriveModeSource, rate2_30) == 0x30, "R3DriveModeSource rate2_30");
_Static_assert(offsetof(R3DriveModeSource, rate2_32) == 0x32, "R3DriveModeSource rate2_32");

/* Trailing scalar fields of the drive-mode table at 0x08CF33F4..0x08CF342F. */
typedef struct R3DriveModeExtras {
    float rate_0;                  /* +0x00 out+0xa8 */
    float rate_1;                  /* +0x04 out+0xac */
    float rate_2;                  /* +0x08 out+0xb0 */
    float value_0C;                /* +0x0c out+0xb4 */
    float copy_B8;                 /* +0x10 out+0xb8 */
    float diff_base;               /* +0x14 out+0xbc */
    float diffs[3];                /* +0x18..+0x23 out+0xc0..c8 */
    float fractions[3];            /* +0x24..+0x2f out+0xcc..d4 */
    float rates[3];                /* +0x30..+0x3b out+0xd8..e0 */
} R3DriveModeExtras;
_Static_assert(sizeof(R3DriveModeExtras) == 0x3c, "R3DriveModeExtras size");
_Static_assert(offsetof(R3DriveModeExtras, diffs) == 0x18, "R3DriveModeExtras diffs");
_Static_assert(offsetof(R3DriveModeExtras, rates) == 0x30, "R3DriveModeExtras rates");

/* Circular list entry cleared by 0x15D310 (link at +0, callable object at +8). */
typedef struct R3ListEntry R3ListEntry;
typedef struct R3ListObject R3ListObject;
typedef struct R3ListObjectVtable R3ListObjectVtable;
typedef void (*R3ListDestroyFn)(R3ListObject *object);
struct R3ListObjectVtable {
    u8 pad_00[0x10];
    GT_FNPTR32(R3ListDestroyFn) method_10;
};
struct R3ListObject {
    GT_PTR32(const R3ListObjectVtable) vtbl_00;
};
struct R3ListEntry {
    GT_PTR32(R3ListEntry) next_00;
    GT_PTR32(R3ListEntry) other_04;
    GT_PTR32(R3ListObject) object_08;
};
_Static_assert(offsetof(R3ListObjectVtable, method_10) == 0x10, "R3ListObjectVtable method_10");

extern const u8 r3_rows_data_004da0e0[]; /* 0x08CDE0E0 mode weight bytes */
extern const u8 r3_rows_data_004da0e4[]; /* 0x08CDE0E4 mode share bytes */
extern const R3DriveModeSource r3_rows_data_004da160; /* 0x08CDE160 */
extern R3DriveModeExtras r3_rows_data_004ef3f4; /* 0x08CF33F4 */

extern float r3_rows_data_0048749c; /* 0x08C8B49C driver aid target 0 */
extern float r3_rows_data_004874a0; /* 0x08C8B4A0 driver aid target 1 */
/* External callees (original EBOOT addresses in the symbol suffix). */
void r3_fn_00142734(void *result, u32 count, const float *xs, const float *ys, u32 mode, u32 zero);
void r3_fn_00155b58(R3CarHolder *slot);
void r3_fn_00156050(R3LeafArray4 *self, u32 index);
void r3_fn_003b80a0(void *self);
s32 r3_fn_00159ec8(R3CarHolder *self, u32 arg);
s32 r3_fn_00159d80(float value, R3CarHolder *self, u32 arg_word);
float r3_fn_0013891c(const R3CarHolder *self, u32 selector);
float r3_fn_0013880c(float x, R3CarHolder *self, u32 wheel, u32 component);
void r3_fn_0013c52c(R3CarHolder *self, const void *arg);
void r3_fn_0013c328(R3CarHolder *self, const void *arg, u32 third);
void r3_fn_0013c290(R3CarHolder *self, const void *arg);
void r3_fn_0013c218(R3CarHolder *self, const void *arg, u32 third);
void r3_fn_00154b94(R3CarHolder *self, u32 flag);
void r3_fn_00157b58(R3CarHolder *self, u32 flag);
void r3_fn_0014e5d4(R3CarHolder *self, u32 mode);
float r3_fn_00141ef8(R3CarHolder *self, s32 mode);
void r3_fn_0014b158(void);
void r3_fn_00140304(void);
float r3_fn_0014807c(R3GridObject *self, s32 row, s32 col);
void r3_fn_00136a4c(R3LevelBlock *block);
void r3_fn_001379c8(u8 *a, u8 *b);
u32 r3_fn_001517bc(const R3CarHolder *self);
void r3_fn_00138a3c(R3CarHolder *self);
u32 r3_fn_00138870(R3CarHolder *self, u32 mask);
u32 r3_fn_00151380(const R3CarHolder *self, u32 index);
R3WheelVectorData *r3_fn_001514a8(const R3CarHolder *self, u32 index);
float r3_fn_003459b8(float x);
float r3_fn_00346430(float a, float b);
float r3_fn_00143918(const R3CarHolder *self, float *out);
float r3_fn_0013ab68(const R3CarHolder *self, float *out);
float r3_fn_0014a87c(R3CarSpec *spec, u32 index, u32 flag, float x, float y);
float r3_fn_00143aa0(const R3CarHolder *self);
float r3_fn_00143c74(R3CarHolder *self, float x);
float r3_fn_001451a0(R3CarHolder *self, float x);
float r3_fn_0015149c(const R3CarHolder *self);
float r3_fn_00150f18(const R3CarHolder *self, u32 index);
void r3_fn_0014019c(void);
void r3_fn_0015be5c(R3SetupTable *self);
void r3_fn_0014b438(void);
u64 r3_fn_0036c2b4(u32 lo, u32 hi, u32 dlo, u32 dhi);
void r3_fn_00330888(R3Mutex *lock);
u32 r3_fn_003e00ac(R3LockedData *object, u32 a, u32 b);
u32 r3_fn_00330b24(R3Mutex *lock);
u32 r3_fn_00154d40(const R3LeafArray4 *self);
void r3_fn_001560d8(R3CarHolder *packet, u32 *out, u32 value);
void r3_fn_0014a9c0(R3CarHolder *self);
float r3_fn_0015cfa4(R3CarSpec *spec, u32 index, float first, float second);
float r3_fn_0015cfd4(R3CarSpec *spec, u32 index, float first, float second);
void r3_fn_003e0120(R3LockedData *object, u32 value);
u32 r3_fn_003dfb38(R3LockedData *object, u32 mask);
void r3_fn_00330ca0(R3Mutex *lock);
void r3_fn_003e03b0(void *object, void *);
void r3_fn_003dffb4(R3LockedData *object, u32 word, u32 value, void *scratch);
void r3_fn_00324d34(void *object);
void r3_fn_00141664(R3CarHolder *self, void *table);
void r3_fn_0015bfbc(R3CarHolder *self, void *table, u32 flag);
void r3_fn_00156004(R3LeafArray4 *self, s32 index);
void r3_fn_001553b8(R3RaceSubRecord *sub);
R3CarHolder *r3_slot_00148ff8(const R3LeafArray4 *self, u32 index);



/* Controller/recorder vtable views and per-car control frames used by the race update (0x149d9c). */
typedef struct R3ControlFrame {
    float value_00;                /* +0x00 */
    float value_04;                /* +0x04 */
    float value_08;                /* +0x08 */
    float value_0C;                /* +0x0c */
    u32 state_10;                  /* +0x10 */
    float grip_14;                 /* +0x14 */
    u32 field_18;                  /* +0x18 */
} R3ControlFrame;
_Static_assert(sizeof(R3ControlFrame) == 0x1c, "R3ControlFrame size");
_Static_assert(offsetof(R3ControlFrame, grip_14) == 0x14, "R3ControlFrame grip_14");

typedef u32 (*R3WorldModeFn)(R3WorldController *self, u32 index);
typedef void (*R3WorldFillInputFn)(R3WorldController *self, u32 index, R3DriverInput *input);
typedef void (*R3WorldFillControlFn)(R3WorldController *self, u32 index, R3ControlFrame *frame);
typedef u32 (*R3WorldFlagFn)(R3WorldController *self, u32 index);
typedef void (*R3WorldGearFn)(R3WorldController *self, u32 index, u8 *gear_state);
typedef float (*R3WorldLimitFn)(R3WorldController *self, u32 index, u32 *out);
typedef void (*R3WorldStateFn)(R3WorldController *self, u32 index, u8 *state);

typedef struct R3WorldControllerVtable {
    u8 pad_00[8];
    GT_FNPTR32(R3WorldModeFn) mode_08;
    GT_FNPTR32(R3WorldFillInputFn) fill_input_0C;
    GT_FNPTR32(R3WorldFillControlFn) fill_control_10;
    u8 pad_14[8];
    GT_FNPTR32(R3WorldFlagFn) flag_1C;
    u8 pad_20[4];
    GT_FNPTR32(R3WorldGearFn) gear_24;
    GT_FNPTR32(R3WorldLimitFn) limit_28;
    u8 pad_2C[4];
    GT_FNPTR32(R3WorldStateFn) state_30;
} R3WorldControllerVtable;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R3WorldControllerVtable, mode_08) == 0x08, "R3WorldControllerVtable mode_08");
_Static_assert(offsetof(R3WorldControllerVtable, fill_input_0C) == 0x0c, "R3WorldControllerVtable fill_input_0C");
_Static_assert(offsetof(R3WorldControllerVtable, fill_control_10) == 0x10, "R3WorldControllerVtable fill_control_10");
_Static_assert(offsetof(R3WorldControllerVtable, flag_1C) == 0x1c, "R3WorldControllerVtable flag_1C");
_Static_assert(offsetof(R3WorldControllerVtable, gear_24) == 0x24, "R3WorldControllerVtable gear_24");
_Static_assert(offsetof(R3WorldControllerVtable, limit_28) == 0x28, "R3WorldControllerVtable limit_28");
_Static_assert(offsetof(R3WorldControllerVtable, state_30) == 0x30, "R3WorldControllerVtable state_30");
#endif
struct R3WorldController {
    GT_PTR32(const R3WorldControllerVtable) vtbl_00;
};

typedef struct R3RecorderFrame {
    float values_00[3];            /* +0x00..+0x0b */
    float values_0C[3];            /* +0x0c..+0x17 */
    float value_18;                /* +0x18 */
    float value_1C;                /* +0x1c */
    float value_20;                /* +0x20 */
    float value_24;                /* +0x24 */
    float value_28;                /* +0x28 */
    float value_2C;                /* +0x2c */
    u32 word_30;                   /* +0x30 */
    u32 word_34;                   /* +0x34 */
    float value_38;                /* +0x38 */
} R3RecorderFrame;
_Static_assert(sizeof(R3RecorderFrame) == 0x3c, "R3RecorderFrame size");
_Static_assert(offsetof(R3RecorderFrame, values_0C) == 0x0c, "R3RecorderFrame values_0C");
_Static_assert(offsetof(R3RecorderFrame, value_20) == 0x20, "R3RecorderFrame value_20");
_Static_assert(offsetof(R3RecorderFrame, value_2C) == 0x2c, "R3RecorderFrame value_2C");
_Static_assert(offsetof(R3RecorderFrame, word_30) == 0x30, "R3RecorderFrame word_30");
_Static_assert(offsetof(R3RecorderFrame, value_38) == 0x38, "R3RecorderFrame value_38");

typedef R3RecorderFrame *(*R3WorldRecordFn)(R3WorldRecorder *self, u32 index);
typedef void (*R3WorldRecordFlushFn)(R3WorldRecorder *self);
typedef struct R3WorldRecorderVtable {
    u8 pad_00[0x18];
    GT_FNPTR32(R3WorldRecordFn) get_18;
    GT_FNPTR32(R3WorldRecordFlushFn) flush_1C;
} R3WorldRecorderVtable;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R3WorldRecorderVtable, get_18) == 0x18, "R3WorldRecorderVtable get_18");
_Static_assert(offsetof(R3WorldRecorderVtable, flush_1C) == 0x1c, "R3WorldRecorderVtable flush_1C");
#endif
struct R3WorldRecorder {
    GT_PTR32(const R3WorldRecorderVtable) vtbl_00;
};


/* Course/group view used by the per-car dynamics update (0x147310). */
typedef struct R3CourseGroupView {
    u8 pad_000[0xe4];
    u8 course_0E4[0x4c];           /* curve headers and course scalars */
    float grass_130;               /* +0x130 */
    float values_134[0x200];       /* +0x134 mode/surface tables */
} R3CourseGroupView;
_Static_assert(offsetof(R3CourseGroupView, course_0E4) == 0xe4, "R3CourseGroupView course_0E4");
_Static_assert(offsetof(R3CourseGroupView, grass_130) == 0x130, "R3CourseGroupView grass_130");
_Static_assert(offsetof(R3CourseGroupView, values_134) == 0x134, "R3CourseGroupView values_134");

/* Function prototypes. */
void leaf_00136854_build_curve_axes(float x, float y, R3CurveAxes_00136854 *out,
                                    const R3CurveSource_00136854 *curve, u32 mirrored);
void leaf_001368d8_build_two_part_curve(float x, float y, float z, R3CurveAxes_001368d8 *out,
                                        const R3CurveSource_001368d8 *curve, u32 mirrored);
float leaf_001386a8_blend_angle_pair(const float *weight_a, const float *source,
                                     const float *weight_b, const float *second);
float leaf_0013880c_wheel_blend(float x, R3CarHolder *self, u32 wheel, u32 component);
u32 leaf_00138870_wheel_mask(R3CarHolder *self, u32 mask);
void leaf_00138968_update_wheel_vectors(R3CarHolder *self);
void leaf_0013c218_apply_parameter(R3CarHolder *self, const R3ParamArg_0013c218 *arg, u32 third);
void leaf_0013c52c_set_shift_light(R3CarHolder *self, const R3ParamArg_0013c52c *arg);
void leaf_0013c5ac_chain_apply_parameter(R3CarHolder *self, const void *arg, u32 third);
void leaf_0013d61c_build_two_axes(void *result, float *first_out, float *second_out,
                                  u32 count, const u8 *first_source, const u8 *second_source);
void leaf_0014019c_init_timer_tables(void);
void leaf_00140304_init_level_table(void);
float leaf_00140768_grip_scale(float x, R3CarHolder *self, u32 braking);
float leaf_001408d4_steering_ratio(float x, R3CarHolder *self);
float leaf_00141f2c_level_scaled(R3CarHolder *self, s32 mode);
float leaf_00136f20_speed_limit_a(R3CarHolder *self, u16 *out);
float leaf_00137058_speed_limit_b(R3CarHolder *self, float *out);
float leaf_001372f8_grip_factor(R3CarHolder *self, float *out);
void leaf_001376ec_update_level(R3CarHolder *self, u32 mode, u32 byte_arg, float input);
void leaf_00137a0c_init_level_scales(void);
void leaf_00137b3c_update_wheel_heat(R3CarHolder *self);
float leaf_00137cdc_wheel_speed_factor(const R3WheelState *object, float *out1, float *out2);
void leaf_00138f04_update_surface_load(R3CarHolder *self);
float leaf_00139064_wheel_adjust(R3CarSpec *base, u32 selector, float unused, float input);
float leaf_0013ab68_wheel_grip_blend(const R3CarHolder *self, float *out);
void leaf_0013aec4_prepare_gear_table(R3CarHolder *self);
void leaf_0013d784_curve_pair(float *out0, float *out1, float *out2,
                              float c, float a, float d, float b);
void leaf_0013d8ac_init_byte_scales(void);
float leaf_001427ac_curve_interp(const R3CurveHeader *curve, float x);
float leaf_00142b38_curve_interp_swap(const R3CurveHeaderSwap *curve, float x);
float leaf_0014a9b4_wheel_mix(R3CarSpec *spec, u32 index, float x);
void leaf_0015be28_reset_tables(R3SetupTable *self);
u32 leaf_0015e5e0_locked_call(R3LockedContext *self, u32 a, u32 b);
void leaf_00145de0_update_rate_state(R3CarHolder *self, u32 flag);
void leaf_0014a738_update_wheel_vectors(R3CarHolder *self);
void leaf_0015069c_apply_wheel_base(R3CarHolder *self);
float leaf_00154410_wheel_interp(R3CarHolder *self, s32 index);
void leaf_00154c18_ring_sample(R3RingState *self, u32 sample);
void leaf_00154e98_reset_subrecord(R3LeafArray4 *self, u32 index);
void leaf_00156050_advance_subrecord(R3LeafArray4 *self, u32 index);
u32 leaf_00138a3c_update_slot_records(R3CarHolder *self);
void leaf_0013ca98_init_wheel_state(R3CarHolder *self, u32 index);
float leaf_00143cf0_ease_towards(R3CarHolder *self);
u32 leaf_0014d1bc_build_rate_table(R3RateSourceA *source_a, R3RateSourceB *source_b,
                                   R3RateOutput *out);
float leaf_0014a87c_spec_mix(R3CarSpec *spec, s32 index, u32 flag, float x, float y);
float leaf_00145b04_ramp_ratio(u32 selector, float x);
float leaf_00147fa0_half_index_scale(R3HalfBaseObject *object, float x);
void leaf_0015536c_set_record_value(R3LeafArray4 *self, u32 index);
void leaf_0014b0ac_apply_steer(R3CarHolder *self, float angle);
float leaf_001526f0_write_wheel_value(R3CarHolder *self, u32 index);
float leaf_00152650_blend_steer(R3CarHolder *self, u32 index, float x);
void leaf_00157fc4_update_load(R3CarHolder *self);
u32 leaf_0015e64c_try_dispatch(R3LockedContext *self, u32 value);
void leaf_0015e918_init_channel(R3LockedContext *self, u32 unused, u32 value);
void leaf_0014b5d0_update_tune(R3CarHolder *self);
void leaf_00145730_interp_extrema(s32 count, const s16 *in, s16 *a_out, s16 *b_out);
void leaf_00148e2c_destroy_array(R3LeafArray4 *self);
u32 leaf_0014d5c4_configure_mode(R3CarSetup *self, u8 *kind, u8 *flag, u8 *driven, u8 *mode,
                               float *factor, float *weight);
void leaf_0014c77c_init_gear_profile(R3CarSetup *setup, R3GearDyno *dyno,
                                     R3RateSourceB *limits);
u32 leaf_001562f8_update_pose_track(R3CarHolder *car, u32 now);
R3GearDyno *leaf_00158394_update_drivetrain(R3CarHolder *car);
u8 r3_fn_0014d5c4(R3CarSetup *setup, u8 *kind, u8 *flag, u8 *driven, u8 *mode,
                  float *factor, float *weight);
float r3_fn_0014d4a4(R3CarSetup *setup, u32 index, float *out_a, float *out_b,
                     float *out_c);
u32 r3_fn_0013d06c(R3CarHolder *object, u32 selector, u32 first, u32 second, s32 zero,
                     float a, float b, float c, float d);
void r3_fn_00155704(R3CarPhysics *state, void *pose, void *pair, s32 delta);
float r3_fn_00157d2c(R3CarHolder *self);
float r3_fn_00143f70(R3CarHolder *self);
float r3_fn_0013b088(R3CarHolder *self);
void leaf_00150898_init_drive_mode_table(void);
void leaf_00150b78_update_drive_state(R3CarHolder *self);
void leaf_00154df8_dispatch_reset(R3LeafArray4 *self, u32 index);
void leaf_0015500c_dispatch_advance(R3LeafArray4 *self, u32 index);
void leaf_0015d310_clear_list(R3ListEntry *self);
void leaf_00153c3c_driver_aid_target(R3CarHolder *self);
s32 leaf_0015a3f4_gear_target(R3CarHolder *self);
u32 leaf_0015ba54_init_cold_block(R3ColdBlock *block, u32 selector);



void leaf_00149d9c_update_race(R3LeafArray4 *world);
void r3_fn_00154ad8(R3CarHolder *car, float speed);
void r3_fn_0014eb68(R3CarHolder *car, R3DriverInput *input);
void r3_fn_0014ea5c(R3CarHolder *car, R3ControlFrame *frame);
void r3_fn_001550a4(R3LeafArray4 *world);
void r3_fn_00154f20(R3LeafArray4 *world);
void r3_fn_00142ec0(R3CarHolder *car);
void r3_fn_0014615c(R3CarHolder *car);
void r3_fn_0014b6c8(R3CarHolder *car);
void r3_fn_00147310(R3CarHolder *car);
void r3_fn_00150ff8(R3CarHolder *car);
void r3_fn_00152930(R3CarHolder *car);
void r3_fn_00152ef4(R3CarHolder *car);
void r3_fn_00139188(R3CarHolder *car);
void r3_fn_0015b7c0(R3LeafArray4 *world);
void r3_fn_0015ac4c(R3CarHolder *car);
void r3_fn_0015cd4c(R3CarHolder *car);
u32 r3_fn_00148cb8(void);
void r3_fn_00150b78(R3CarHolder *car);
void r3_fn_00153c3c(R3CarHolder *car);


void leaf_00147310_update_car_dynamics(R3CarHolder *car);
void r3_fn_00146c4c(R3CarHolder *car);
void r3_fn_00158140(R3CarHolder *car);
void r3_fn_00158394(R3CarHolder *car);
void r3_fn_001597cc(R3CarHolder *car);
void r3_fn_00146600(R3CarHolder *car);
void r3_fn_00145f44(R3CarHolder *car);
void r3_fn_0014601c(R3CarHolder *car);
void r3_fn_00146e54(R3CarHolder *car, u32 flag);
void r3_fn_00146a7c(R3CarHolder *car, u32 flag);

void r3_fn_00145de0(R3CarHolder *car, u32 flag);
void r3_fn_00157fc4(R3CarHolder *car);
float r3_fn_00145b9c(float value, float *sign_out);

#endif
