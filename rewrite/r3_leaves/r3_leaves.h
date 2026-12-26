/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
/*
 * Gran Turismo PSP (EU UCES01248 v2.00) - unsorted leaf rewrites (R3), shared header.
 *
 * Typed views of the in-memory game state records reached by the leaf rewrites.
 * Offsets follow the 32-bit guest layouts (asserted on the PSP build).
 */
#ifndef GT_R3_LEAVES_H
#define GT_R3_LEAVES_H

#include "../include/gt_types.h"
#include "../include/gt_fpu.h"

static __inline__ __attribute__((unused)) float r3_bits_f32(u32 v)
{
    float f;
    __builtin_memcpy(&f, &v, 4);
    return f;
}
static __inline__ __attribute__((unused)) u32 r3_f32_bits(float v)
{
    u32 u;
    __builtin_memcpy(&u, &v, 4);
    return u;
}
/* Exact Allegrex scalar FPU semantics shared with runtime/vfpu/fpu_ops.hpp. */
static __inline__ __attribute__((unused)) s32 r3_trunc_f32(float value) { return gt_fpu_trunc_w(value); }
static __inline__ __attribute__((unused)) float r3_mul(float a, float b) { return gt_fpu_mul(a, b); }

/* -------------------------------------------------------------------------- */
/* Shared in-memory state records (R3 leaves, batch and misc)                  */
/* -------------------------------------------------------------------------- */

/* Transmission/gear profile at spec+0x270 (shift thresholds and mode byte). */
typedef struct R3GearProfile {
    u8 mode_00;                    /* +0x00 */
    u8 byte_01;                    /* +0x01 */
    u8 kind_02;                    /* +0x02 */
    u8 pad_03;                     /* +0x03 */
    u8 byte_04;                    /* +0x04 */
    u8 pad_05[3];                  /* +0x05..+0x07 */
    float value_08;                /* +0x08 */
    u8 pad_0C[4];                  /* +0x0c..+0x0f */
    u8 byte_10;                    /* +0x10 */
    u8 mode_11;                    /* +0x11 */
    u8 kind_12;                    /* +0x12 */
    u8 byte_13;                    /* +0x13 */
    u8 bytes_14[2];                /* +0x14..+0x15 */
    u8 byte_16;                    /* +0x16 */
    u8 byte_17;                    /* +0x17 */
    u8 pad_18[4];                  /* +0x18..+0x1b */
    float values_1C[6];            /* +0x1c..+0x33 */
    u16 half_34;                   /* +0x34..+0x35 */
    u16 limit_36;                  /* +0x36 */
    u8 pad_38[8];                  /* +0x38..+0x3f */
} R3GearProfile;
_Static_assert(sizeof(R3GearProfile) == 0x40, "R3GearProfile size");
_Static_assert(offsetof(R3GearProfile, mode_00) == 0x00, "R3GearProfile mode_00");
_Static_assert(offsetof(R3GearProfile, value_08) == 0x08, "R3GearProfile value_08");
_Static_assert(offsetof(R3GearProfile, byte_10) == 0x10, "R3GearProfile byte_10");
_Static_assert(offsetof(R3GearProfile, mode_11) == 0x11, "R3GearProfile mode_11");
_Static_assert(offsetof(R3GearProfile, kind_12) == 0x12, "R3GearProfile kind_12");
_Static_assert(offsetof(R3GearProfile, byte_13) == 0x13, "R3GearProfile byte_13");
_Static_assert(offsetof(R3GearProfile, byte_16) == 0x16, "R3GearProfile byte_16");
_Static_assert(offsetof(R3GearProfile, byte_17) == 0x17, "R3GearProfile byte_17");
_Static_assert(offsetof(R3GearProfile, limit_36) == 0x36, "R3GearProfile limit_36");
_Static_assert(offsetof(R3GearProfile, half_34) == 0x34, "R3GearProfile half_34");

/* Full gear/axle/suspension record at spec+0x270 (0x14c77c output, 0x14d1bc input). */
typedef struct R3GearDyno {
    u8 kind_00;                    /* +0x00 */
    u8 flag_01;                    /* +0x01 */
    u8 driven_02;                  /* +0x02 */
    u8 mode_03;                    /* +0x03 */
    u8 flag_04;                    /* +0x04 */
    u8 pad_05[3];                  /* +0x05..+0x07 */
    float factor_08;               /* +0x08 */
    float weight_0C;               /* +0x0c */
    u8 count_10;                   /* +0x10 */
    u8 mode_11;                    /* +0x11 */
    u8 kind_12;                    /* +0x12 */
    u8 byte_13;                    /* +0x13 */
    u8 bytes_14[2];                /* +0x14..+0x15 */
    u8 byte_16;                    /* +0x16 */
    u8 byte_17;                    /* +0x17 */
    float value_18;                /* +0x18 */
    float values_1C[2];            /* +0x1c..+0x23 */
    float values_24[2];            /* +0x24..+0x2b */
    float values_2C[2];            /* +0x2c..+0x33 */
    u16 half_34;                   /* +0x34 */
    u16 limit_36;                  /* +0x36 */
    u16 halfwords_38[8];           /* +0x38..+0x47 */
    u16 halfwords_48[8];           /* +0x48..+0x57 */
    float values_58[10];           /* +0x58..+0x7f */
    float values_80[10];           /* +0x80..+0xa7 */
    float values_A8[2];            /* +0xa8..+0xaf */
    float values_B0[2];            /* +0xb0..+0xb7 */
    float values_B8[2];            /* +0xb8..+0xbf */
    float values_C0[2];            /* +0xc0..+0xc7 */
    u8 pad_C8[8];                  /* +0xc8..+0xcf */
    float values_D0[2];            /* +0xd0..+0xd7 */
    float values_D8[2];            /* +0xd8..+0xdf */
    float value_E0;                /* +0xe0 */
    float value_E4;                /* +0xe4 */
    float values_E8[2];            /* +0xe8..+0xef */
} R3GearDyno;
_Static_assert(sizeof(R3GearDyno) == 0xf0, "R3GearDyno size");
_Static_assert(offsetof(R3GearDyno, factor_08) == 0x08, "R3GearDyno factor_08");
_Static_assert(offsetof(R3GearDyno, count_10) == 0x10, "R3GearDyno count_10");
_Static_assert(offsetof(R3GearDyno, bytes_14) == 0x14, "R3GearDyno bytes_14");
_Static_assert(offsetof(R3GearDyno, half_34) == 0x34, "R3GearDyno half_34");
_Static_assert(offsetof(R3GearDyno, limit_36) == 0x36, "R3GearDyno limit_36");
_Static_assert(offsetof(R3GearDyno, values_58) == 0x58, "R3GearDyno values_58");
_Static_assert(offsetof(R3GearDyno, values_A8) == 0xa8, "R3GearDyno values_A8");
_Static_assert(offsetof(R3GearDyno, values_E8) == 0xe8, "R3GearDyno values_E8");

/* One 0x268-byte tyre/parameter slot inside the static spec block. */
typedef struct R3TyreSlot {
    float base_00;                 /* +0x00 */
    u8 pad_04[4];                  /* +0x04..+0x07 */
    float values_08[151];          /* +0x08..+0x263 */
    float value_264;               /* +0x264 */
} R3TyreSlot;
typedef struct R3TyreSlotBytes {
    u8 pad_00[0x250];              /* +0x00..+0x24f */
    u8 byte_250;                   /* +0x250 */
    u8 byte_251;                   /* +0x251 */
} R3TyreSlotBytes;
_Static_assert(sizeof(R3TyreSlot) == 0x268, "R3TyreSlot size");
_Static_assert(offsetof(R3TyreSlot, base_00) == 0x00, "R3TyreSlot base_00");
_Static_assert(offsetof(R3TyreSlot, values_08) == 0x08, "R3TyreSlot values_08");

/* One 0x74-byte suspension row of the static spec block (rows at +0x36c). */
typedef struct R3SpecRow {
    float value_00;                /* +0x00 */
    float value_04;                /* +0x04 */
    u8 pad_08[0x30];               /* +0x08..+0x37 */
    float value_38;                /* +0x38 */
    union {
        u8 pad_3C[0x38];           /* +0x3c..+0x73 */
        struct {
            u8 pad_3C_lo[0x2c];    /* +0x3c..+0x67 */
            u8 curve_448[0x0c];    /* +0x68..+0x73 (row1) */
        };
    };
} R3SpecRow;
_Static_assert(sizeof(R3SpecRow) == 0x74, "R3SpecRow size");
_Static_assert(offsetof(R3SpecRow, value_00) == 0x00, "R3SpecRow value_00");
_Static_assert(offsetof(R3SpecRow, value_04) == 0x04, "R3SpecRow value_04");
_Static_assert(offsetof(R3SpecRow, value_38) == 0x38, "R3SpecRow value_38");
_Static_assert(offsetof(R3SpecRow, curve_448) == 0x68, "R3SpecRow curve_448");

/* Static car specification block (owner +0x0c). */
typedef struct R3CarSpec {
    float value_00;                /* +0x00 */
    float value_04;                /* +0x04 */
    float value_08;                /* +0x08 */
    float value_0C;                /* +0x0c */
    float values_10[2];            /* +0x10..+0x17 */
    u8 pad_0018[8];                /* +0x18..+0x1f */
    float values_20[4];            /* +0x20..+0x2f */
    u8 pad_0030[0x22];             /* +0x30..+0x51 */
    u8 kind_52;                    /* +0x52 */
    u8 pad_0053[9];                /* +0x53..+0x5b */
    float value_5C;                /* +0x5c */
    u8 pad_0060[8];                /* +0x60..+0x67 */
    float value_68;                /* +0x68 */
    float value_6C;                /* +0x6c */
    float value_70;                /* +0x70 */
    float value_74;                /* +0x74 */
    float value_78;                /* +0x78 */
    u8 pad_007C[0xbc];             /* +0x7c..+0x137 */
    float value_138;               /* +0x138 */
    float value_13C;               /* +0x13c */
    float value_140;               /* +0x140 */
    u8 pad_0144[4];                /* +0x144..+0x147 */
    float value_148;               /* +0x148 */
    float value_14C;               /* +0x14c */
    float values_150[4];           /* +0x150..+0x15f */
    float values_160[2];           /* +0x160..+0x167 */
    float values_168[2];           /* +0x168..+0x16f */
    s16 half_170;                  /* +0x170 */
    u8 pad_172[0x0a];              /* +0x172..+0x17b */
    float values_17C[24];          /* +0x17c..+0x1db */
    float values_1DC[24];          /* +0x1dc..+0x23b */
    u16 value_23C;                 /* +0x23c */
    u16 half_23E;                  /* +0x23e */
    u8 pad_0240[0x2c];             /* +0x240..+0x26b */
    float value_26C;               /* +0x26c */
    R3GearProfile gear_profile;    /* +0x270 */
    u8 pad_02B0[0x18];             /* +0x2b0..+0x2c7 */
    float values_2C8[2];           /* +0x2c8..+0x2cf */
    u8 pad_02D0[0x20];             /* +0x2d0..+0x2ef */
    float values_2F0[10];          /* +0x2f0..+0x317 */
    float values_318[4];           /* +0x318..+0x327 */
    union {
        float pair_ratio_328[2];   /* +0x328..+0x32f */
        float pair_328[2];
    };
    float values_330[15];          /* +0x330..+0x36b */
    R3SpecRow rows_36C[2];         /* +0x36c..+0x453 */
    u8 curve_454[0x0c];            /* +0x454..+0x45f */
    u8 pad_0460[0x40];             /* +0x460..+0x49f */
    float values_4A0[2];           /* +0x4a0..+0x4a7 */
    R3TyreSlot slots_4A8[6];       /* +0x4a8..+0x1317 */
    union {
        u8 tyre_index[3][0x18];    /* +0x1318..+0x135f */
        struct {
            u8 pad_1318[0x30];     /* +0x1318..+0x1347 */
            float value_1348;      /* +0x1348..+0x134b */
            float value_134C;      /* +0x134c..+0x134f */
            float values_1350[2];  /* +0x1350..+0x1357 */
            u8 pad_1358[8];        /* +0x1358..+0x135f */
        };
    };
    float value_1360;              /* +0x1360 */
    u8 pad_1364[8];                /* +0x1364..+0x136b */
    float origin_136C[2];          /* +0x136c..+0x1373 */
    float step_1374[2];            /* +0x1374..+0x137b */
    u8 pad_137C[8];                /* +0x137c..+0x1383 */
    float values_1384[2];          /* +0x1384..+0x138b */
    u8 pad_138C[4];                /* +0x138c..+0x138f */
    float value_1390;              /* +0x1390 */
    float value_1394;              /* +0x1394 */
    union {
        float value_1398;          /* +0x1398 */
        float values_1398[2];      /* +0x1398..+0x139f pair */
    };
    float values_13A0[3];          /* +0x13a0..+0x13ab */
    u8 pad_13AC[8];                /* +0x13ac..+0x13b3 */
    float values_13B4[2];          /* +0x13b4..+0x13bb */
    float values_13BC[2];          /* +0x13bc..+0x13c3 */
    float values_13C4[2];          /* +0x13c4..+0x13cb */
    u8 pad_13CC[4];                /* +0x13cc..+0x13cf */
    float value_13D0;              /* +0x13d0 */
    float value_13D4;              /* +0x13d4 */
    float values_13D8[2];          /* +0x13d8..+0x13df */
    u8 pad_13E0[2];                /* +0x13e0..+0x13e1 */
    u8 byte_13E2;                  /* +0x13e2 */
    u8 boost_13E3;                 /* +0x13e3 */
    u8 pad_13E4[0x14];             /* +0x13e4..+0x13f7 */
    float value_13F8;              /* +0x13f8 */
    float value_13FC;              /* +0x13fc */
    u8 pad_1400[4];                /* +0x1400..+0x1403 */
    float values_1404[2];          /* +0x1404..+0x140b */
    u8 byte_140C;                  /* +0x140c */
    u8 byte_140D;                  /* +0x140d */
    u8 byte_140E;                  /* +0x140e */
    u8 kind_140F;                  /* +0x140f */
    float value_1410;              /* +0x1410 */
    float value_1414;              /* +0x1414 */
    float rate_1418;               /* +0x1418 */
    float value_141C;              /* +0x141c */
    u8 pad_1420[0x10];             /* +0x1420..+0x142f */
    u8 field_1430[0x38];           /* +0x1430..+0x1467 tune block */
    float value_1468;              /* +0x1468 */
    u8 byte_146C;                  /* +0x146c */
    u8 byte_146D;                  /* +0x146d */
    u8 pad_146E[2];                /* +0x146e..+0x146f */
    float value_1470;              /* +0x1470 */
    float value_1474;              /* +0x1474 */
    float shift_light_1478;        /* +0x1478 */
    u8 pad_147C[0x21];             /* +0x147c..+0x149c */
    u8 weight_count_149D;          /* +0x149d */
    u8 pad_149E[2];                /* +0x149e..+0x149f */
} R3CarSpec;
_Static_assert(sizeof(R3CarSpec) == 0x14A0, "R3CarSpec size");
_Static_assert(offsetof(R3CarSpec, kind_52) == 0x52, "R3CarSpec kind_52");
_Static_assert(offsetof(R3CarSpec, value_68) == 0x68, "R3CarSpec value_68");
_Static_assert(offsetof(R3CarSpec, value_6C) == 0x6c, "R3CarSpec value_6C");
_Static_assert(offsetof(R3CarSpec, value_70) == 0x70, "R3CarSpec value_70");
_Static_assert(offsetof(R3CarSpec, value_74) == 0x74, "R3CarSpec value_74");
_Static_assert(offsetof(R3CarSpec, value_00) == 0x00, "R3CarSpec value_00");
_Static_assert(offsetof(R3CarSpec, values_10) == 0x10, "R3CarSpec values_10");
_Static_assert(offsetof(R3CarSpec, values_20) == 0x20, "R3CarSpec values_20");
_Static_assert(offsetof(R3CarSpec, byte_140E) == 0x140e, "R3CarSpec byte_140E");
_Static_assert(offsetof(R3CarSpec, value_04) == 0x04, "R3CarSpec value_04");
_Static_assert(offsetof(R3CarSpec, value_140) == 0x140, "R3CarSpec value_140");
_Static_assert(offsetof(R3CarSpec, value_148) == 0x148, "R3CarSpec value_148");
_Static_assert(offsetof(R3CarSpec, value_23C) == 0x23c, "R3CarSpec value_23C");
_Static_assert(offsetof(R3CarSpec, half_23E) == 0x23e, "R3CarSpec half_23E");
_Static_assert(offsetof(R3CarSpec, values_2C8) == 0x2c8, "R3CarSpec values_2C8");
_Static_assert(offsetof(R3CarSpec, value_26C) == 0x26c, "R3CarSpec value_26C");
_Static_assert(offsetof(R3CarSpec, gear_profile) == 0x270, "R3CarSpec gear_profile");
_Static_assert(offsetof(R3CarSpec, slots_4A8) == 0x4a8, "R3CarSpec slots_4A8");
_Static_assert(offsetof(R3CarSpec, tyre_index) == 0x1318, "R3CarSpec tyre_index");
_Static_assert(offsetof(R3CarSpec, value_1360) == 0x1360, "R3CarSpec value_1360");
_Static_assert(offsetof(R3CarSpec, value_134C) == 0x134c, "R3CarSpec value_134C");
_Static_assert(offsetof(R3CarSpec, values_13A0) == 0x13a0, "R3CarSpec values_13A0");
_Static_assert(offsetof(R3CarSpec, curve_454) == 0x454, "R3CarSpec curve_454");
_Static_assert(offsetof(R3CarSpec, values_4A0) == 0x4a0, "R3CarSpec values_4A0");
_Static_assert(offsetof(R3CarSpec, values_1350) == 0x1350, "R3CarSpec values_1350");
_Static_assert(offsetof(R3CarSpec, values_318) == 0x318, "R3CarSpec values_318");
_Static_assert(offsetof(R3CarSpec, pair_ratio_328) == 0x328, "R3CarSpec pair_ratio_328");
_Static_assert(offsetof(R3CarSpec, values_330) == 0x330, "R3CarSpec values_330");
_Static_assert(offsetof(R3CarSpec, rows_36C) == 0x36c, "R3CarSpec rows_36C");
_Static_assert(offsetof(R3CarSpec, value_13D0) == 0x13d0, "R3CarSpec value_13D0");
_Static_assert(offsetof(R3CarSpec, byte_13E2) == 0x13e2, "R3CarSpec byte_13E2");
_Static_assert(offsetof(R3CarSpec, boost_13E3) == 0x13e3, "R3CarSpec boost_13E3");
_Static_assert(offsetof(R3CarSpec, byte_140C) == 0x140c, "R3CarSpec byte_140C");
_Static_assert(offsetof(R3CarSpec, byte_140D) == 0x140d, "R3CarSpec byte_140D");
_Static_assert(offsetof(R3CarSpec, kind_140F) == 0x140f, "R3CarSpec kind_140F");
_Static_assert(offsetof(R3CarSpec, rate_1418) == 0x1418, "R3CarSpec rate_1418");
_Static_assert(offsetof(R3CarSpec, value_1410) == 0x1410, "R3CarSpec value_1410");
_Static_assert(offsetof(R3CarSpec, value_1414) == 0x1414, "R3CarSpec value_1414");
_Static_assert(offsetof(R3CarSpec, value_141C) == 0x141c, "R3CarSpec value_141C");
_Static_assert(offsetof(R3CarSpec, shift_light_1478) == 0x1478, "R3CarSpec shift_light_1478");
_Static_assert(offsetof(R3CarSpec, weight_count_149D) == 0x149d, "R3CarSpec weight_count_149D");

/* Car setup record loaded from the race/save data (source of the setup reads). */
typedef struct R3CarSetup {
    u8 pad_00;                     /* +0x00 */
    u8 byte_01;                    /* +0x01 */
    u8 pad_02[0x26];               /* +0x02..+0x27 */
    u8 byte_28;                    /* +0x28 */
    u8 pad_29[0x13];               /* +0x29..+0x3b */
    u8 byte_3C;                    /* +0x3c */
    u8 pad_3D[0x7b];               /* +0x3d..+0xb7 */
    u16 value_B8;                  /* +0xb8 */
    u8 pad_BA[4];                  /* +0xba..+0xbd */
    u8 byte_BE;                    /* +0xbe */
    u8 pad_BF[0x0f];               /* +0xbf..+0xcd */
    u16 value_CE;                  /* +0xce */
    u8 pad_D0[0x40];               /* +0xd0..+0x10f */
    u8 byte_110;                   /* +0x110 */
    u8 byte_111;                   /* +0x111 */
    u8 pad_112[0x16];              /* +0x112..+0x127 */
    union {
        u16 word_128;              /* +0x128 */
        struct {
            u8 byte_128;           /* +0x128 */
            u8 byte_129;           /* +0x129 */
        };
    };
    u8 byte_12A;                   /* +0x12a */
    u8 byte_12B;                   /* +0x12b */
    u8 byte_12C;                   /* +0x12c */
    u8 byte_12D;                   /* +0x12d */
    u8 pad_12E[0x0a];              /* +0x12e..+0x137 */
    s16 levels_138[10];            /* +0x138..+0x14b */
    u8 pad_14C[4];                 /* +0x14c..+0x14f */
    s16 half_150;                  /* +0x150 */
    s16 half_152;                  /* +0x152 */
    u8 byte_154;                   /* +0x154 */
    u8 byte_155;                   /* +0x155 */
    u8 byte_156;                   /* +0x156 */
    u8 byte_157;                   /* +0x157 */
    u8 byte_158;                   /* +0x158 */
    u8 pad_159[7];                 /* +0x159..+0x15f */
    u8 byte_160;                   /* +0x160 */
    u8 pad_161[3];                 /* +0x161..+0x163 */
    s16 half_164;                  /* +0x164 */
    s16 half_166;                  /* +0x166 */
    s8 bytes_168[2];               /* +0x168..+0x169 */
    u8 bytes_16A[2];               /* +0x16a..+0x16b */
    u8 bytes_16C[2];               /* +0x16c..+0x16d */
    u8 bytes_16E[2];               /* +0x16e..+0x16f */
    u8 pad_170[4];                 /* +0x170..+0x173 */
    s16 half_174[2];               /* +0x174..+0x177 */
    u8 pad_178[0x88];              /* +0x178..+0x1ff */
} R3CarSetup;
_Static_assert(sizeof(R3CarSetup) == 0x200, "R3CarSetup size");
_Static_assert(offsetof(R3CarSetup, byte_01) == 0x01, "R3CarSetup byte_01");
_Static_assert(offsetof(R3CarSetup, byte_28) == 0x28, "R3CarSetup byte_28");
_Static_assert(offsetof(R3CarSetup, byte_3C) == 0x3c, "R3CarSetup byte_3C");
_Static_assert(offsetof(R3CarSetup, byte_110) == 0x110, "R3CarSetup byte_110");
_Static_assert(offsetof(R3CarSetup, byte_111) == 0x111, "R3CarSetup byte_111");
_Static_assert(offsetof(R3CarSetup, word_128) == 0x128, "R3CarSetup word_128");
_Static_assert(offsetof(R3CarSetup, byte_128) == 0x128, "R3CarSetup byte_128");
_Static_assert(offsetof(R3CarSetup, byte_129) == 0x129, "R3CarSetup byte_129");
_Static_assert(offsetof(R3CarSetup, byte_12A) == 0x12a, "R3CarSetup byte_12A");
_Static_assert(offsetof(R3CarSetup, byte_12B) == 0x12b, "R3CarSetup byte_12B");
_Static_assert(offsetof(R3CarSetup, byte_12C) == 0x12c, "R3CarSetup byte_12C");
_Static_assert(offsetof(R3CarSetup, byte_12D) == 0x12d, "R3CarSetup byte_12D");
_Static_assert(offsetof(R3CarSetup, byte_158) == 0x158, "R3CarSetup byte_158");
_Static_assert(offsetof(R3CarSetup, value_B8) == 0xb8, "R3CarSetup value_B8");
_Static_assert(offsetof(R3CarSetup, byte_BE) == 0xbe, "R3CarSetup byte_BE");
_Static_assert(offsetof(R3CarSetup, value_CE) == 0xce, "R3CarSetup value_CE");
_Static_assert(offsetof(R3CarSetup, levels_138) == 0x138, "R3CarSetup levels_138");
_Static_assert(offsetof(R3CarSetup, half_150) == 0x150, "R3CarSetup half_150");
_Static_assert(offsetof(R3CarSetup, half_152) == 0x152, "R3CarSetup half_152");
_Static_assert(offsetof(R3CarSetup, byte_154) == 0x154, "R3CarSetup byte_154");
_Static_assert(offsetof(R3CarSetup, byte_155) == 0x155, "R3CarSetup byte_155");
_Static_assert(offsetof(R3CarSetup, byte_156) == 0x156, "R3CarSetup byte_156");
_Static_assert(offsetof(R3CarSetup, byte_157) == 0x157, "R3CarSetup byte_157");
_Static_assert(offsetof(R3CarSetup, byte_160) == 0x160, "R3CarSetup byte_160");
_Static_assert(offsetof(R3CarSetup, half_164) == 0x164, "R3CarSetup half_164");
_Static_assert(offsetof(R3CarSetup, half_166) == 0x166, "R3CarSetup half_166");
_Static_assert(offsetof(R3CarSetup, bytes_168) == 0x168, "R3CarSetup bytes_168");
_Static_assert(offsetof(R3CarSetup, bytes_16A) == 0x16a, "R3CarSetup bytes_16A");
_Static_assert(offsetof(R3CarSetup, bytes_16C) == 0x16c, "R3CarSetup bytes_16C");
_Static_assert(offsetof(R3CarSetup, bytes_16E) == 0x16e, "R3CarSetup bytes_16E");
_Static_assert(offsetof(R3CarSetup, half_174) == 0x174, "R3CarSetup half_174");

/* Sub-block at setup+0x58 holding the tyre byte at +3. */
typedef struct R3SetupByte3 {
    u8 pad_00[3];
    u8 value_03;
} R3SetupByte3;
_Static_assert(sizeof(R3SetupByte3) == 4, "R3SetupByte3 size");
_Static_assert(offsetof(R3SetupByte3, value_03) == 3, "R3SetupByte3 value_03");

/* 0x20-byte sub-block at car physics +0x4d0. */
typedef struct R3CarSubBlock {
    union {
        struct {
            u32 word_00;
            u32 word_04;
            u32 word_08;
            u32 word_0C;
            u32 word_10;
            u32 word_14;
            u32 word_18;
            u32 word_1C;
        };
        struct {
            u8 pad_00[0x14];
            u8 flag_14;
            u8 pad_15[3];
        };
        struct {
            u32 words[8];
        };
    };
} R3CarSubBlock;
_Static_assert(sizeof(R3CarSubBlock) == 0x20, "R3CarSubBlock size");
_Static_assert(offsetof(R3CarSubBlock, word_00) == 0x00, "R3CarSubBlock word_00");
_Static_assert(offsetof(R3CarSubBlock, word_14) == 0x14, "R3CarSubBlock word_14");
_Static_assert(offsetof(R3CarSubBlock, flag_14) == 0x14, "R3CarSubBlock flag_14");

/* Per-wheel state record (car physics +0x70 + index*0x118). */
typedef struct R3WheelState {
    float value_00;                /* +0x00 */
    float value_04;                /* +0x04 */
    float value_08;                /* +0x08 */
    float value_0C;                /* +0x0c */
    float value_10;                /* +0x10 */
    u8 pad_14[8];                  /* +0x14..+0x1b */
    float value_1C;                /* +0x1c */
    float value_20;                /* +0x20 */
    float value_24;                /* +0x24 */
    u8 pad_28[4];                  /* +0x28..+0x2b */
    float value_2C;                /* +0x2c */
    float value_30;                /* +0x30 */
    float value_34;                /* +0x34 */
    float value_38;                /* +0x38 */
    float value_3C;                /* +0x3c */
    float value_40;                /* +0x40 */
    float value_44;                /* +0x44 */
    float value_48;                /* +0x48 */
    float value_4C;                /* +0x4c */
    u8 pad_50;                     /* +0x50 */
    s8 byte_51;                    /* +0x51 */
    s8 byte_52;                    /* +0x52 */
    u8 byte_53;                    /* +0x53 */
    float value_54;                /* +0x54 */
    float value_58;                /* +0x58 */
    float value_5C;                /* +0x5c */
    u8 pad_60[4];                  /* +0x60..+0x63 */
    float value_64;                /* +0x64 */
    float value_68;                /* +0x68 */
    float value_6C;                /* +0x6c..+0x6f */
    float value_70;                /* +0x70 */
    float value_74;                /* +0x74 */
    float value_78;                /* +0x78 */
    float value_7C;                /* +0x7c */
    float value_80;                /* +0x80 */
    float value_84;                /* +0x84 */
    float value_88;                /* +0x88 */
    float value_8C;                /* +0x8c */
    float value_90;                /* +0x90 */
    float value_94;                /* +0x94 */
    float value_98;                /* +0x98 */
    float value_9C;                /* +0x9c */
    float value_A0;                /* +0xa0 */
    union {
        u32 field_A4;              /* +0xa4 */
        float value_A4;            /* +0xa4 */
    };
    float value_A8;                /* +0xa8 */
    float value_AC;                /* +0xac */
    float value_B0;                /* +0xb0 */
    float value_B4;                /* +0xb4 */
    union {
        float value_B8;            /* +0xb8 */
        struct {
            u8 byte_B8;            /* +0xb8 */
            u8 byte_B9;            /* +0xb9 */
            u16 pad_BA;            /* +0xba */
        };
    };
    float value_BC;                /* +0xbc */
    u8 pad_C0[4];                  /* +0xc0..+0xc3 */
    float value_C4;                /* +0xc4 */
    float value_C8;                /* +0xc8 */
    float value_CC;                /* +0xcc */
    float value_D0;                /* +0xd0 */
    float compression_velocity_D4; /* +0xd4 */
    float value_D8;                /* +0xd8 */
    u8 pad_DC[4];                  /* +0xdc..+0xdf */
    float value_E0;                /* +0xe0 */
    u8 pad_E4[5];                  /* +0xe4..+0xe8 */
    u8 kind_E9;                    /* +0xe9 */
    u8 pad_EA[0x0e];               /* +0xea..+0xf7 */
    float value_F8;                /* +0xf8 */
    u8 pad_FC[4];                  /* +0xfc..+0xff */
    float value_100;               /* +0x100 */
    float value_104;               /* +0x104 */
    float value_108;               /* +0x108 */
    u8 byte_10C;                   /* +0x10c */
    u8 pad_10D[0x0b];              /* +0x10d..+0x117 */
} R3WheelState;
_Static_assert(sizeof(R3WheelState) == 0x118, "R3WheelState size");
_Static_assert(offsetof(R3WheelState, value_00) == 0x00, "R3WheelState value_00");
_Static_assert(offsetof(R3WheelState, value_04) == 0x04, "R3WheelState value_04");
_Static_assert(offsetof(R3WheelState, value_08) == 0x08, "R3WheelState value_08");
_Static_assert(offsetof(R3WheelState, value_C8) == 0xc8, "R3WheelState value_C8");
_Static_assert(offsetof(R3WheelState, value_0C) == 0x0c, "R3WheelState value_0C");
_Static_assert(offsetof(R3WheelState, value_10) == 0x10, "R3WheelState value_10");
_Static_assert(offsetof(R3WheelState, value_1C) == 0x1c, "R3WheelState value_1C");
_Static_assert(offsetof(R3WheelState, value_20) == 0x20, "R3WheelState value_20");
_Static_assert(offsetof(R3WheelState, value_2C) == 0x2c, "R3WheelState value_2C");
_Static_assert(offsetof(R3WheelState, value_30) == 0x30, "R3WheelState value_30");
_Static_assert(offsetof(R3WheelState, value_4C) == 0x4c, "R3WheelState value_4C");
_Static_assert(offsetof(R3WheelState, byte_51) == 0x51, "R3WheelState byte_51");
_Static_assert(offsetof(R3WheelState, byte_52) == 0x52, "R3WheelState byte_52");
_Static_assert(offsetof(R3WheelState, byte_53) == 0x53, "R3WheelState byte_53");
_Static_assert(offsetof(R3WheelState, value_64) == 0x64, "R3WheelState value_64");
_Static_assert(offsetof(R3WheelState, value_68) == 0x68, "R3WheelState value_68");
_Static_assert(offsetof(R3WheelState, value_70) == 0x70, "R3WheelState value_70");
_Static_assert(offsetof(R3WheelState, value_74) == 0x74, "R3WheelState value_74");
_Static_assert(offsetof(R3WheelState, value_78) == 0x78, "R3WheelState value_78");
_Static_assert(offsetof(R3WheelState, value_7C) == 0x7c, "R3WheelState value_7C");
_Static_assert(offsetof(R3WheelState, value_A0) == 0xa0, "R3WheelState value_A0");
_Static_assert(offsetof(R3WheelState, value_84) == 0x84, "R3WheelState value_84");
_Static_assert(offsetof(R3WheelState, value_90) == 0x90, "R3WheelState value_90");
_Static_assert(offsetof(R3WheelState, value_AC) == 0xac, "R3WheelState value_AC");
_Static_assert(offsetof(R3WheelState, value_BC) == 0xbc, "R3WheelState value_BC");
_Static_assert(offsetof(R3WheelState, value_CC) == 0xcc, "R3WheelState value_CC");
_Static_assert(offsetof(R3WheelState, compression_velocity_D4) == 0xd4, "R3WheelState compression_velocity_D4");
_Static_assert(offsetof(R3WheelState, value_F8) == 0xf8, "R3WheelState value_F8");
_Static_assert(offsetof(R3WheelState, kind_E9) == 0xe9, "R3WheelState kind_E9");

typedef struct R3TripleFloat {
    float x_00;
    float y_04;
    float z_08;
} R3TripleFloat;
_Static_assert(sizeof(R3TripleFloat) == 0x0c, "R3TripleFloat size");
_Static_assert(offsetof(R3TripleFloat, y_04) == 0x04, "R3TripleFloat y_04");
_Static_assert(offsetof(R3TripleFloat, z_08) == 0x08, "R3TripleFloat z_08");

/* Car physics state record (owner +0x08). */
typedef struct R3CarPhysics {
    u8 byte_00;                    /* +0x00 */
    u8 byte_01;                    /* +0x01 */
    u8 byte_02;                    /* +0x02 */
    s8 mode_03;                    /* +0x03 */
    u8 byte_04;                    /* +0x04 */
    u8 byte_05;                    /* +0x05 */
    u8 pad_06[2];                  /* +0x06..+0x07 */
    s8 mode_08;                    /* +0x08 */
    u8 byte_09;                    /* +0x09 */
    u8 pad_0A;                     /* +0x0a */
    u8 byte_0B;                    /* +0x0b */
    union {
        u16 half_0C;               /* +0x0c */
        struct {
            u8 byte_0C;            /* +0x0c */
            u8 byte_0D;            /* +0x0d */
        };
    };
    u8 byte_0E;                    /* +0x0e */
    u8 byte_0F;                    /* +0x0f */
    union {
        struct {
            float value_10;        /* +0x10 */
            float value_14;        /* +0x14 */
            float value_18;        /* +0x18 */
        };
        float values_10[3];        /* +0x10..+0x1b */
    };
    float value_1C;                /* +0x1c */
    float value_20;                /* +0x20 */
    float value_24;                /* +0x24 */
    float value_28;                /* +0x28 */
    float value_2C;                /* +0x2c */
    float value_30;                /* +0x30 */
    float values_34[3];            /* +0x34..+0x3f */
    float value_40;                /* +0x40 */
    float value_44;                /* +0x44 */
    float value_48;                /* +0x48 */
    float value_4C;                /* +0x4c */
    float value_50;                /* +0x50 */
    float value_54;                /* +0x54 */
    u8 pad_58[8];                  /* +0x58..+0x5f */
    float value_60;                /* +0x60 */
    float values_64[3];            /* +0x64..+0x6f */
    R3WheelState wheels[4];        /* +0x70..+0x4cf */
    R3CarSubBlock block_4D0;       /* +0x4d0..+0x4ef */
    float value_4F0;               /* +0x4f0 */
    float value_4F4;               /* +0x4f4 */
    float value_4F8;               /* +0x4f8 */
    float value_4FC;               /* +0x4fc */
    u16 field_500;                 /* +0x500 */
    u16 field_502;                 /* +0x502 */
    u32 pad_504;                   /* +0x504 */
    s16 steer_508;                 /* +0x508 */
    u8 byte_50A;                   /* +0x50a */
    u8 pad_50B;                    /* +0x50b */
    union {
        u16 half_50C;              /* +0x50c */
        struct {
            u8 gear_mode_50C;      /* +0x50c */
            u8 pad_50D;            /* +0x50d */
        };
    };
    u8 byte_50E;                   /* +0x50e */
    u8 byte_50F;                   /* +0x50f */
    union {
        u16 half_510;              /* +0x510..+0x511 */
        struct {
            s8 sbyte_510;          /* +0x510 */
            s8 sbyte_511;          /* +0x511 */
        };
        struct {
            u8 byte_510;           /* +0x510 */
            u8 byte_511;           /* +0x511 */
        };
    };
    u8 byte_512;                   /* +0x512 */
    u8 pad_513[5];                 /* +0x513..+0x517 */
    float value_518;               /* +0x518 */
    u8 pad_51C[4];                 /* +0x51c..+0x51f */
    float value_520;               /* +0x520 */
    u8 pad_524[0x0c];              /* +0x524..+0x52f */
    float value_530;               /* +0x530 */
    float throttle_534;            /* +0x534 */
    float field_538;               /* +0x538 */
    float value_53C;               /* +0x53c..+0x53f */
    u8 preset_slots_540[6];        /* +0x540..+0x545 (indexed by 1..6) */
    u8 pad_546[0x0a];              /* +0x546..+0x54f */
    float value_550;               /* +0x550..+0x553 */
    u8 pad_554[4];                 /* +0x554..+0x557 */
    float value_558;               /* +0x558..+0x55b */
    u8 pad_55C[4];                 /* +0x55c..+0x55f */
    float value_560;               /* +0x560 */
    float value_564;               /* +0x564 */
    u8 pad_568[8];                 /* +0x568..+0x56f */
    u32 field_570;                 /* +0x570 */
    u32 field_574;                 /* +0x574 */
    u8 pad_578;                    /* +0x578 */
    u8 byte_579;                   /* +0x579 */
    u8 pad_57A[2];                 /* +0x57a..+0x57b */
    float value_57C;               /* +0x57c */
    float value_580;               /* +0x580 */
    u8 pad_584[0xa];               /* +0x584..+0x58d */
    s16 half_58E;                  /* +0x58e */
    float value_590;               /* +0x590 */
    float value_594;               /* +0x594 */
    union {
        u32 field_598;             /* +0x598 */
        float value_598;           /* +0x598 */
    };
    u8 pad_59C[8];                 /* +0x59c..+0x5a3 */
    float value_5A4;               /* +0x5a4 */
    float value_5A8;               /* +0x5a8 */
    float value_5AC;               /* +0x5ac */
    float value_5B0;               /* +0x5b0 */
    u8 pad_5B4[0xd];               /* +0x5b4..+0x5c0 */
    u8 boost_on_5C1;               /* +0x5c1 */
    u16 timer_5C2;                 /* +0x5c2 */
    u32 ticks_5C4;                 /* +0x5c4 */
    float value_5C8;               /* +0x5c8 */
    float value_5CC;               /* +0x5cc */
    float level_5D0;               /* +0x5d0 */
    float level_5D4;               /* +0x5d4 */
    float threshold_5D8;           /* +0x5d8 */
    float threshold_5DC;           /* +0x5dc */
    float value_5E0;               /* +0x5e0 */
    float value_5E4;               /* +0x5e4 */
    float value_5E8;               /* +0x5e8 */
    float value_5EC;               /* +0x5ec */
    float value_5F0;               /* +0x5f0 */
    float value_5F4;               /* +0x5f4 */
    union {
        u16 half_5F8;              /* +0x5f8 */
        struct {
            u8 gear_5F8;           /* +0x5f8 */
            u8 coasting_5F9;       /* +0x5f9 */
        };
    };
    u8 byte_5FA;                   /* +0x5fa */
    u8 pad_5FB;                    /* +0x5fb */
    union {
        struct {
            float value_5FC;       /* +0x5fc */
            float value_600;       /* +0x600 */
        };
        float values_5FC[2];       /* +0x5fc..+0x603 */
    };
    float values_604[2];           /* +0x604..+0x60b */
    u8 bytes_60C[2];               /* +0x60c..+0x60d */
    u8 byte_60E;                   /* +0x60e */
    u8 byte_60F;                   /* +0x60f */
    union {
        struct {
            union {
                u32 field_610;     /* +0x610 */
                float value_610;   /* +0x610 */
            };
            u32 field_614;         /* +0x614 */
        };
        float targets_610[2];      /* +0x610..+0x617 */
    };
    R3TripleFloat history_618[5];  /* +0x618..+0x653 */
    u8 pad_654[0x24];              /* +0x654..+0x677 */
    u8 byte_678;                   /* +0x678 */
    u8 byte_679;                   /* +0x679 */
    u8 byte_67A;                   /* +0x67a */
    u8 pad_67B[1];                 /* +0x67b */
    float value_67C;               /* +0x67c */
    float value_680;               /* +0x680 */
    u8 pad_684[4];                 /* +0x684..+0x687 */
    float value_688;               /* +0x688 */
    float field_68C;               /* +0x68c */
    u32 field_690;                 /* +0x690 */
    u32 field_694;                 /* +0x694 */
    u8 pad_698[4];                 /* +0x698..+0x69b */
    u8 byte_69C;                   /* +0x69c */
    u8 pad_69D[3];                 /* +0x69d..+0x69f */
    float value_6A0;               /* +0x6a0 */
    float value_6A4;               /* +0x6a4 */
    float value_6A8;               /* +0x6a8 */
    u8 pad_6AC[4];                 /* +0x6ac..+0x6af */
    float value_6B0;               /* +0x6b0 */
    float value_6B4;               /* +0x6b4 */
    float value_6B8;               /* +0x6b8 */
    float value_6BC;               /* +0x6bc */
    union {
        u32 field_6C0;             /* +0x6c0 */
        float float_6C0;           /* +0x6c0 */
    };
    float value_6C4;               /* +0x6c4 */
    float value_6C8;               /* +0x6c8 */
    union {
        struct {
            float value_6CC;       /* +0x6cc */
            float value_6D0;       /* +0x6d0 */
            float value_6D4;       /* +0x6d4 */
        };
        float values_6CC[3];       /* +0x6cc..+0x6d7 */
    };
    u8 pad_6D8[4];                 /* +0x6d8..+0x6db */
    float value_6DC;               /* +0x6dc */
    float value_6E0;               /* +0x6e0 */
    float value_6E4;               /* +0x6e4 */
    float value_6E8;               /* +0x6e8 */
    float value_6EC;               /* +0x6ec */
    float value_6F0;               /* +0x6f0 */
    float value_6F4;               /* +0x6f4 */
    float value_6F8;               /* +0x6f8 */
    float value_6FC;               /* +0x6fc */
    float value_700;               /* +0x700 */
    float value_704;               /* +0x704 */
    float value_708;               /* +0x708 */
    float value_70C;               /* +0x70c */
    u8 pad_710[4];                 /* +0x710..+0x713 */
    float value_714;               /* +0x714 */
    float value_718;               /* +0x718 */
    u8 pad_71C[4];                 /* +0x71c..+0x71f */
    float value_720;               /* +0x720 */
    union {
        u32 field_724;             /* +0x724 */
        float float_724;           /* +0x724 */
    };
    union {
        u32 field_728;             /* +0x728 */
        float float_728;           /* +0x728 */
    };
    u32 field_72C;                 /* +0x72c */
    u8 byte_730;                   /* +0x730 */
    u8 byte_731;                   /* +0x731 */
    u8 byte_732;                   /* +0x732 */
    u8 byte_733;                   /* +0x733 */
    u8 pad_734[3];                 /* +0x734..+0x736 */
    u8 byte_737;                   /* +0x737 */
    u8 pad_738[8];                 /* +0x738..+0x73f */
    float value_740;               /* +0x740 */
    u32 field_744;                 /* +0x744 */
    s8 level_kind_748;             /* +0x748 */
    s8 level_sub_749;              /* +0x749 */
    u8 timer_74A;                  /* +0x74a */
    u8 flags_74B;                  /* +0x74b */
    s16 half_74C;                  /* +0x74c */
    union {
        u8 pad_74E[2];             /* +0x74e..+0x74f */
        struct {
            u8 byte_74E;           /* +0x74e */
            u8 byte_74F;           /* +0x74f */
        };
    };
    float value_750;               /* +0x750 */
    float value_754;               /* +0x754 */
    float steer_758;               /* +0x758 */
    u8 pad_75C[8];                 /* +0x75c..+0x763 */
    u8 gear_764[0x14];             /* +0x764..+0x777 */
    union {
        u32 word_778;
        float float_778;
        struct {
            u8 state_778;
            u8 byte_779;
            u8 pad_77A[2];
        };
    };
    union {
        u32 word_77C;              /* +0x77c */
        float float_77C;           /* +0x77c */
        struct {
            s8 byte_77C;           /* +0x77c */
            s8 byte_77D;           /* +0x77d */
            u16 pad_77E;           /* +0x77e..+0x77f */
        };
    };
    union {
        u32 word_780;              /* +0x780 */
        float float_780;           /* +0x780 */
        struct {
            s8 byte_780;           /* +0x780 */
            u8 byte_781;           /* +0x781 */
            u8 pad_782[2];         /* +0x782..+0x783 */
        };
    };
    union {
        struct {
            u32 word_784;          /* +0x784 */
            u32 word_788;          /* +0x788 */
        };
        u32 tail_u32_784[2];
        float tail_784[2];
    };
} R3CarPhysics;
_Static_assert(sizeof(R3CarPhysics) == 0x78C, "R3CarPhysics size");
_Static_assert(offsetof(R3CarPhysics, byte_00) == 0x00, "R3CarPhysics byte_00");
_Static_assert(offsetof(R3CarPhysics, mode_03) == 0x03, "R3CarPhysics mode_03");
_Static_assert(offsetof(R3CarPhysics, byte_05) == 0x05, "R3CarPhysics byte_05");
_Static_assert(offsetof(R3CarPhysics, half_0C) == 0x0c, "R3CarPhysics half_0C");
_Static_assert(offsetof(R3CarPhysics, value_1C) == 0x1c, "R3CarPhysics value_1C");
_Static_assert(offsetof(R3CarPhysics, value_24) == 0x24, "R3CarPhysics value_24");
_Static_assert(offsetof(R3CarPhysics, value_30) == 0x30, "R3CarPhysics value_30");
_Static_assert(offsetof(R3CarPhysics, values_34) == 0x34, "R3CarPhysics values_34");
_Static_assert(offsetof(R3CarPhysics, value_40) == 0x40, "R3CarPhysics value_40");
_Static_assert(offsetof(R3CarPhysics, value_54) == 0x54, "R3CarPhysics value_54");
_Static_assert(offsetof(R3CarPhysics, value_564) == 0x564, "R3CarPhysics value_564");
_Static_assert(offsetof(R3CarPhysics, float_780) == 0x780, "R3CarPhysics float_780");
_Static_assert(offsetof(R3CarPhysics, history_618) == 0x618, "R3CarPhysics history_618");
_Static_assert(offsetof(R3CarPhysics, byte_678) == 0x678, "R3CarPhysics byte_678");
_Static_assert(offsetof(R3CarPhysics, byte_67A) == 0x67a, "R3CarPhysics byte_67A");
_Static_assert(offsetof(R3CarPhysics, value_520) == 0x520, "R3CarPhysics value_520");
_Static_assert(offsetof(R3CarPhysics, mode_08) == 0x08, "R3CarPhysics mode_08");
_Static_assert(offsetof(R3CarPhysics, value_5E4) == 0x5e4, "R3CarPhysics value_5E4");
_Static_assert(offsetof(R3CarPhysics, value_5E8) == 0x5e8, "R3CarPhysics value_5E8");
_Static_assert(offsetof(R3CarPhysics, value_6A0) == 0x6a0, "R3CarPhysics value_6A0");
_Static_assert(offsetof(R3CarPhysics, value_6A4) == 0x6a4, "R3CarPhysics value_6A4");
_Static_assert(offsetof(R3CarPhysics, value_6B0) == 0x6b0, "R3CarPhysics value_6B0");
_Static_assert(offsetof(R3CarPhysics, values_10) == 0x10, "R3CarPhysics values_10");
_Static_assert(offsetof(R3CarPhysics, values_6CC) == 0x6cc, "R3CarPhysics values_6CC");
_Static_assert(offsetof(R3CarPhysics, byte_0B) == 0x0b, "R3CarPhysics byte_0B");
_Static_assert(offsetof(R3CarPhysics, value_6E4) == 0x6e4, "R3CarPhysics value_6E4");
_Static_assert(offsetof(R3CarPhysics, value_6E8) == 0x6e8, "R3CarPhysics value_6E8");
_Static_assert(offsetof(R3CarPhysics, value_6EC) == 0x6ec, "R3CarPhysics value_6EC");
_Static_assert(offsetof(R3CarPhysics, value_6F0) == 0x6f0, "R3CarPhysics value_6F0");
_Static_assert(offsetof(R3CarPhysics, value_6F4) == 0x6f4, "R3CarPhysics value_6F4");
_Static_assert(offsetof(R3CarPhysics, value_6F8) == 0x6f8, "R3CarPhysics value_6F8");
_Static_assert(offsetof(R3CarPhysics, value_6FC) == 0x6fc, "R3CarPhysics value_6FC");
_Static_assert(offsetof(R3CarPhysics, value_700) == 0x700, "R3CarPhysics value_700");
_Static_assert(offsetof(R3CarPhysics, value_704) == 0x704, "R3CarPhysics value_704");
_Static_assert(offsetof(R3CarPhysics, value_70C) == 0x70c, "R3CarPhysics value_70C");
_Static_assert(offsetof(R3CarSpec, value_78) == 0x78, "R3CarSpec value_78");
_Static_assert(offsetof(R3CarPhysics, byte_0E) == 0x0e, "R3CarPhysics byte_0E");
_Static_assert(offsetof(R3CarPhysics, byte_0F) == 0x0f, "R3CarPhysics byte_0F");
_Static_assert(offsetof(R3CarPhysics, wheels) == 0x70, "R3CarPhysics wheels");
_Static_assert(offsetof(R3CarPhysics, block_4D0) == 0x4d0, "R3CarPhysics block_4D0");
_Static_assert(offsetof(R3CarPhysics, field_500) == 0x500, "R3CarPhysics field_500");
_Static_assert(offsetof(R3CarPhysics, steer_508) == 0x508, "R3CarPhysics steer_508");
_Static_assert(offsetof(R3CarPhysics, byte_50A) == 0x50a, "R3CarPhysics byte_50A");
_Static_assert(offsetof(R3CarPhysics, gear_mode_50C) == 0x50c, "R3CarPhysics gear_mode_50C");
_Static_assert(offsetof(R3CarPhysics, half_50C) == 0x50c, "R3CarPhysics half_50C");
_Static_assert(offsetof(R3CarPhysics, sbyte_510) == 0x510, "R3CarPhysics sbyte_510");
_Static_assert(offsetof(R3CarPhysics, sbyte_511) == 0x511, "R3CarPhysics sbyte_511");
_Static_assert(offsetof(R3CarPhysics, byte_50E) == 0x50e, "R3CarPhysics byte_50E");
_Static_assert(offsetof(R3CarPhysics, byte_50F) == 0x50f, "R3CarPhysics byte_50F");
_Static_assert(offsetof(R3CarPhysics, byte_510) == 0x510, "R3CarPhysics byte_510");
_Static_assert(offsetof(R3CarPhysics, byte_512) == 0x512, "R3CarPhysics byte_512");
_Static_assert(offsetof(R3CarPhysics, throttle_534) == 0x534, "R3CarPhysics throttle_534");
_Static_assert(offsetof(R3CarPhysics, field_538) == 0x538, "R3CarPhysics field_538");
_Static_assert(offsetof(R3CarPhysics, preset_slots_540) == 0x540, "R3CarPhysics preset_slots_540");
_Static_assert(offsetof(R3CarPhysics, field_570) == 0x570, "R3CarPhysics field_570");
_Static_assert(offsetof(R3CarPhysics, field_574) == 0x574, "R3CarPhysics field_574");
_Static_assert(offsetof(R3CarPhysics, byte_579) == 0x579, "R3CarPhysics byte_579");
_Static_assert(offsetof(R3CarPhysics, value_57C) == 0x57c, "R3CarPhysics value_57C");
_Static_assert(offsetof(R3CarPhysics, value_580) == 0x580, "R3CarPhysics value_580");
_Static_assert(offsetof(R3CarPhysics, half_58E) == 0x58e, "R3CarPhysics half_58E");
_Static_assert(offsetof(R3CarPhysics, value_590) == 0x590, "R3CarPhysics value_590");
_Static_assert(offsetof(R3CarPhysics, value_594) == 0x594, "R3CarPhysics value_594");
_Static_assert(offsetof(R3CarPhysics, field_598) == 0x598, "R3CarPhysics field_598");
_Static_assert(offsetof(R3CarPhysics, value_5A8) == 0x5a8, "R3CarPhysics value_5A8");
_Static_assert(offsetof(R3CarPhysics, value_5AC) == 0x5ac, "R3CarPhysics value_5AC");
_Static_assert(offsetof(R3CarPhysics, boost_on_5C1) == 0x5c1, "R3CarPhysics boost_on_5C1");
_Static_assert(offsetof(R3CarPhysics, timer_5C2) == 0x5c2, "R3CarPhysics timer_5C2");
_Static_assert(offsetof(R3CarPhysics, ticks_5C4) == 0x5c4, "R3CarPhysics ticks_5C4");
_Static_assert(offsetof(R3CarPhysics, value_5C8) == 0x5c8, "R3CarPhysics value_5C8");
_Static_assert(offsetof(R3CarPhysics, value_5CC) == 0x5cc, "R3CarPhysics value_5CC");
_Static_assert(offsetof(R3CarPhysics, level_5D0) == 0x5d0, "R3CarPhysics level_5D0");
_Static_assert(offsetof(R3CarPhysics, level_5D4) == 0x5d4, "R3CarPhysics level_5D4");
_Static_assert(offsetof(R3CarPhysics, threshold_5D8) == 0x5d8, "R3CarPhysics threshold_5D8");
_Static_assert(offsetof(R3CarPhysics, threshold_5DC) == 0x5dc, "R3CarPhysics threshold_5DC");
_Static_assert(offsetof(R3CarPhysics, value_5E0) == 0x5e0, "R3CarPhysics value_5E0");
_Static_assert(offsetof(R3CarPhysics, gear_5F8) == 0x5f8, "R3CarPhysics gear_5F8");
_Static_assert(offsetof(R3CarPhysics, coasting_5F9) == 0x5f9, "R3CarPhysics coasting_5F9");
_Static_assert(offsetof(R3CarPhysics, byte_60E) == 0x60e, "R3CarPhysics byte_60E");
_Static_assert(offsetof(R3CarPhysics, byte_60F) == 0x60f, "R3CarPhysics byte_60F");
_Static_assert(offsetof(R3CarPhysics, field_610) == 0x610, "R3CarPhysics field_610");
_Static_assert(offsetof(R3CarPhysics, targets_610) == 0x610, "R3CarPhysics targets_610");
_Static_assert(offsetof(R3CarPhysics, field_694) == 0x694, "R3CarPhysics field_694");
_Static_assert(offsetof(R3CarPhysics, gear_764) == 0x764, "R3CarPhysics gear_764");
_Static_assert(offsetof(R3CarPhysics, field_614) == 0x614, "R3CarPhysics field_614");
_Static_assert(offsetof(R3CarPhysics, byte_67A) == 0x67a, "R3CarPhysics byte_67A");
_Static_assert(offsetof(R3CarPhysics, field_68C) == 0x68c, "R3CarPhysics field_68C");
_Static_assert(offsetof(R3CarPhysics, field_6C0) == 0x6c0, "R3CarPhysics field_6C0");
_Static_assert(offsetof(R3CarPhysics, value_6C4) == 0x6c4, "R3CarPhysics value_6C4");
_Static_assert(offsetof(R3CarPhysics, value_6DC) == 0x6dc, "R3CarPhysics value_6DC");
_Static_assert(offsetof(R3CarPhysics, value_6CC) == 0x6cc, "R3CarPhysics value_6CC");
_Static_assert(offsetof(R3CarPhysics, value_6D0) == 0x6d0, "R3CarPhysics value_6D0");
_Static_assert(offsetof(R3CarPhysics, value_6D4) == 0x6d4, "R3CarPhysics value_6D4");
_Static_assert(offsetof(R3CarPhysics, field_724) == 0x724, "R3CarPhysics field_724");
_Static_assert(offsetof(R3CarPhysics, field_728) == 0x728, "R3CarPhysics field_728");
_Static_assert(offsetof(R3CarPhysics, field_72C) == 0x72c, "R3CarPhysics field_72C");
_Static_assert(offsetof(R3CarPhysics, byte_730) == 0x730, "R3CarPhysics byte_730");
_Static_assert(offsetof(R3CarPhysics, byte_731) == 0x731, "R3CarPhysics byte_731");
_Static_assert(offsetof(R3CarPhysics, byte_732) == 0x732, "R3CarPhysics byte_732");
_Static_assert(offsetof(R3CarPhysics, byte_733) == 0x733, "R3CarPhysics byte_733");
_Static_assert(offsetof(R3CarPhysics, byte_737) == 0x737, "R3CarPhysics byte_737");
_Static_assert(offsetof(R3CarPhysics, value_740) == 0x740, "R3CarPhysics value_740");
_Static_assert(offsetof(R3CarPhysics, field_744) == 0x744, "R3CarPhysics field_744");
_Static_assert(offsetof(R3CarPhysics, level_kind_748) == 0x748, "R3CarPhysics level_kind_748");
_Static_assert(offsetof(R3CarPhysics, level_sub_749) == 0x749, "R3CarPhysics level_sub_749");
_Static_assert(offsetof(R3CarPhysics, timer_74A) == 0x74a, "R3CarPhysics timer_74A");
_Static_assert(offsetof(R3CarPhysics, flags_74B) == 0x74b, "R3CarPhysics flags_74B");
_Static_assert(offsetof(R3CarPhysics, half_74C) == 0x74c, "R3CarPhysics half_74C");
_Static_assert(offsetof(R3CarPhysics, steer_758) == 0x758, "R3CarPhysics steer_758");
_Static_assert(offsetof(R3CarPhysics, word_778) == 0x778, "R3CarPhysics word_778");
_Static_assert(offsetof(R3CarPhysics, state_778) == 0x778, "R3CarPhysics state_778");
_Static_assert(offsetof(R3CarPhysics, word_77C) == 0x77c, "R3CarPhysics word_77C");
_Static_assert(offsetof(R3CarPhysics, byte_77D) == 0x77d, "R3CarPhysics byte_77D");
_Static_assert(offsetof(R3CarPhysics, word_780) == 0x780, "R3CarPhysics word_780");
_Static_assert(offsetof(R3CarPhysics, word_784) == 0x784, "R3CarPhysics word_784");
_Static_assert(offsetof(R3CarSpec, value_138) == 0x138, "R3CarSpec value_138");
_Static_assert(offsetof(R3CarSpec, value_1394) == 0x1394, "R3CarSpec value_1394");
_Static_assert(offsetof(R3CarSpec, origin_136C) == 0x136c, "R3CarSpec origin_136C");
_Static_assert(offsetof(R3CarSpec, step_1374) == 0x1374, "R3CarSpec step_1374");
_Static_assert(offsetof(R3CarPhysics, word_788) == 0x788, "R3CarPhysics word_788");

/* Per-wheel configuration record (stride 0x38 in the wheel config array). */
typedef struct R3WheelConfig {
    float value_00;                /* +0x00 */
    float value_04;                /* +0x04 */
    float value_08;                /* +0x08 */
    u8 pad_0C[4];                  /* +0x0c..+0x0f */
    float value_10;                /* +0x10 */
    float value_14;                /* +0x14 */
    float value_18;                /* +0x18 */
    float value_1C;                /* +0x1c */
    float value_20;                /* +0x20 */
    u8 pad_24[8];                  /* +0x24..+0x2b */
    u8 byte_2C;                    /* +0x2c */
    u8 kind_2D;                    /* +0x2d */
    u8 byte_2E;                    /* +0x2e */
    u8 flags_2F;                   /* +0x2f */
    u32 word_30;                   /* +0x30 */
    u32 word_34;                   /* +0x34 */
} R3WheelConfig;
_Static_assert(sizeof(R3WheelConfig) == 0x38, "R3WheelConfig size");
_Static_assert(offsetof(R3WheelConfig, value_00) == 0x00, "R3WheelConfig value_00");
_Static_assert(offsetof(R3WheelConfig, value_04) == 0x04, "R3WheelConfig value_04");
_Static_assert(offsetof(R3WheelConfig, value_08) == 0x08, "R3WheelConfig value_08");
_Static_assert(offsetof(R3WheelConfig, value_10) == 0x10, "R3WheelConfig value_10");
_Static_assert(offsetof(R3WheelConfig, value_14) == 0x14, "R3WheelConfig value_14");
_Static_assert(offsetof(R3WheelConfig, kind_2D) == 0x2d, "R3WheelConfig kind_2D");
_Static_assert(offsetof(R3WheelConfig, flags_2F) == 0x2f, "R3WheelConfig flags_2F");
_Static_assert(offsetof(R3WheelConfig, word_30) == 0x30, "R3WheelConfig word_30");
_Static_assert(offsetof(R3WheelConfig, word_34) == 0x34, "R3WheelConfig word_34");

/* Blend values returned by 0x1511b0 (chassis record +0x880; indexed far arrays). */
typedef struct R3ChassisValues {
    float value_00;                /* +0x00 */
    float value_04;                /* +0x04 */
    float value_08;                /* +0x08 */
    float value_0C;                /* +0x0c */
    float value_10;                /* +0x10 */
    float value_14;                /* +0x14 */
    float value_18;                /* +0x18 */
    float value_1C;                /* +0x1c */
    float value_20;                /* +0x20 */
    float value_24;                /* +0x24 */
    float value_28;                /* +0x28 */
    float value_2C;                /* +0x2c */
    float value_30;                /* +0x30 */
    float value_34;                /* +0x34 */
    float value_38;                /* +0x38 */
    float value_3C;                /* +0x3c */
    float value_40;                /* +0x40 */
    float value_44;                /* +0x44 */
    float values_48[4];            /* +0x48..+0x57 */
    float far_58[4];               /* +0x58..+0x67 */
    float far_68[4];               /* +0x68..+0x77 */
    float far_78[4];               /* +0x78..+0x87 */
    float far_88[4];               /* +0x88..+0x97 */
    float values_98[4];            /* +0x98..+0xa7 */
    float far_A8[4];               /* +0xa8..+0xb7 */
    float far_B8[4];               /* +0xb8..+0xc7 */
    R3TripleFloat vectors_C8[4];   /* +0xc8..+0xf7 */
    float far_F8[4];               /* +0xf8..+0x107 */
    float value_108;               /* +0x108 */
    float value_10C;               /* +0x10c */
} R3ChassisValues;
_Static_assert(sizeof(R3ChassisValues) == 0x110, "R3ChassisValues size");
_Static_assert(offsetof(R3ChassisValues, value_1C) == 0x1c, "R3ChassisValues value_1C");
_Static_assert(offsetof(R3ChassisValues, value_24) == 0x24, "R3ChassisValues value_24");
_Static_assert(offsetof(R3ChassisValues, value_34) == 0x34, "R3ChassisValues value_34");
_Static_assert(offsetof(R3ChassisValues, vectors_C8) == 0xc8, "R3ChassisValues vectors_C8");
_Static_assert(offsetof(R3ChassisValues, values_98) == 0x98, "R3ChassisValues values_98");
_Static_assert(offsetof(R3ChassisValues, far_F8) == 0xf8, "R3ChassisValues far_F8");
_Static_assert(offsetof(R3ChassisValues, value_10C) == 0x10c, "R3ChassisValues value_10C");

typedef struct R3ChassisRecord {
    u8 pad_00[0x880];              /* +0x00..+0x87f */
    R3ChassisValues values_880;    /* +0x880..+0x98b */
} R3ChassisRecord;
_Static_assert(sizeof(R3ChassisRecord) == 0x990, "R3ChassisRecord size");
_Static_assert(offsetof(R3ChassisRecord, values_880) == 0x880, "R3ChassisRecord values_880");

typedef struct R3WheelVectorArray R3WheelVectorArray;

/* Car holder: chassis data at +0x04, physics at +0x08, wheel configs at +0x10. */
typedef struct R3CarHolder {
    GT_PTR32(struct R3RaceGroup) group_00;   /* +0x00 */
    GT_PTR32(R3ChassisRecord) chassis;      /* +0x04 */
    GT_PTR32(R3CarPhysics) car;             /* +0x08 */
    GT_PTR32(R3CarSpec) spec;               /* +0x0c */
    GT_PTR32(R3WheelConfig) wheels;         /* +0x10 */
    GT_PTR32(R3WheelVectorArray) wheel_vectors; /* +0x14 */
} R3CarHolder;
#if __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(R3CarHolder) == 0x18, "R3CarHolder size");
_Static_assert(offsetof(R3CarHolder, group_00) == 0x00, "R3CarHolder group_00");
_Static_assert(offsetof(R3CarHolder, chassis) == 0x04, "R3CarHolder chassis");
_Static_assert(offsetof(R3CarHolder, car) == 0x08, "R3CarHolder car");
_Static_assert(offsetof(R3CarHolder, spec) == 0x0c, "R3CarHolder spec");
_Static_assert(offsetof(R3CarHolder, wheels) == 0x10, "R3CarHolder wheels");
_Static_assert(offsetof(R3CarHolder, wheel_vectors) == 0x14, "R3CarHolder wheel_vectors");
#endif

typedef struct R3SpecHolderC {
    u8 pad_00[0x0c];
    GT_PTR32(R3CarSpec) spec;
} R3SpecHolderC;

typedef struct R3CarStateSetup {
    u8 pad_00[0x08];
    GT_PTR32(R3CarPhysics) owner;
    GT_PTR32(R3CarSpec) setup;
} R3CarStateSetup;

typedef struct R3Object14 {
    u8 pad_00[0x14];
    float x_14;
    float y_18;
    float z_1C;
} R3Object14;
_Static_assert(sizeof(R3Object14) == 0x20, "R3Object14 size");
_Static_assert(offsetof(R3Object14, x_14) == 0x14, "R3Object14 x_14");
_Static_assert(offsetof(R3Object14, y_18) == 0x18, "R3Object14 y_18");
_Static_assert(offsetof(R3Object14, z_1C) == 0x1c, "R3Object14 z_1C");

typedef struct R3Object14Holder {
    u8 pad_00[0x14];
    GT_PTR32(R3Object14) object;
} R3Object14Holder;

typedef struct R3SpecHolder14 {
    u8 pad_00[0x10];
    GT_PTR32(R3WheelConfig) array;
} R3SpecHolder14;

/* Object referenced by the "allowed" property family (pointer at +0x80). */
typedef struct R3AllowedTarget {
    u8 pad_00[0x20];               /* +0x00..+0x1f */
    float value_20;                /* +0x20 */
    float value_24;                /* +0x24 */
    s16 field_28;                  /* +0x28 */
    s16 field_2A;                  /* +0x2a */
    s16 field_2C;                  /* +0x2c */
    s16 field_2E;                  /* +0x2e */
    u32 flags_30;                  /* +0x30 */
    u8 pad_34[4];                  /* +0x34..+0x37 */
} R3AllowedTarget;
_Static_assert(sizeof(R3AllowedTarget) == 0x38, "R3AllowedTarget size");
_Static_assert(offsetof(R3AllowedTarget, value_20) == 0x20, "R3AllowedTarget value_20");
_Static_assert(offsetof(R3AllowedTarget, value_24) == 0x24, "R3AllowedTarget value_24");
_Static_assert(offsetof(R3AllowedTarget, field_28) == 0x28, "R3AllowedTarget field_28");
_Static_assert(offsetof(R3AllowedTarget, field_2A) == 0x2a, "R3AllowedTarget field_2A");
_Static_assert(offsetof(R3AllowedTarget, field_2C) == 0x2c, "R3AllowedTarget field_2C");
_Static_assert(offsetof(R3AllowedTarget, field_2E) == 0x2e, "R3AllowedTarget field_2E");
_Static_assert(offsetof(R3AllowedTarget, flags_30) == 0x30, "R3AllowedTarget flags_30");

/* Scene node record used by the flag/ancestor leaves (parent at +0x54). */
typedef struct R3SceneNode {
    u8 pad_00[0x54];               /* +0x00..+0x53 */
    GT_PTR32(struct R3SceneNode) parent_54; /* +0x54 */
    u8 pad_58[0x4c];               /* +0x58..+0xa3 */
    float vec_a4;                  /* +0xa4 */
    float vec_a8;                  /* +0xa8 */
    u8 pad_ac[8];                  /* +0xac..+0xb3 */
    float vec_b4;                  /* +0xb4 */
    float vec_b8;                  /* +0xb8 */
    u8 pad_bc[0x24];               /* +0xbc..+0xdf */
    u32 flags_e0;                  /* +0xe0 */
    u32 flags_e4;                  /* +0xe4 */
    u8 pad_e8[0x10];               /* +0xe8..+0xf7 */
} R3SceneNode;
#if __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(R3SceneNode) == 0xf8, "R3SceneNode size");
_Static_assert(offsetof(R3SceneNode, parent_54) == 0x54, "R3SceneNode parent_54");
_Static_assert(offsetof(R3SceneNode, vec_a4) == 0xa4, "R3SceneNode vec_a4");
_Static_assert(offsetof(R3SceneNode, vec_a8) == 0xa8, "R3SceneNode vec_a8");
_Static_assert(offsetof(R3SceneNode, vec_b4) == 0xb4, "R3SceneNode vec_b4");
_Static_assert(offsetof(R3SceneNode, vec_b8) == 0xb8, "R3SceneNode vec_b8");
_Static_assert(offsetof(R3SceneNode, flags_e0) == 0xe0, "R3SceneNode flags_e0");
_Static_assert(offsetof(R3SceneNode, flags_e4) == 0xe4, "R3SceneNode flags_e4");
#endif

typedef struct R3FloatPair {
    float x_00;
    float y_04;
} R3FloatPair;
_Static_assert(sizeof(R3FloatPair) == 8, "R3FloatPair size");
_Static_assert(offsetof(R3FloatPair, y_04) == 4, "R3FloatPair y_04");

/* Curve lookup record (count at +0x00, float table pointers at +0x04/+0x08). */
typedef struct R3CurveRecord {
    s16 count_00;                  /* +0x00 */
    u8 pad_02[2];                  /* +0x02..+0x03 */
    GT_PTR32(const float) values_04;        /* +0x04 */
    GT_PTR32(const float) values_08;        /* +0x08 */
} R3CurveRecord;
#if __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(R3CurveRecord) == 0x0c, "R3CurveRecord size");
_Static_assert(offsetof(R3CurveRecord, values_04) == 0x04, "R3CurveRecord values_04");
_Static_assert(offsetof(R3CurveRecord, values_08) == 0x08, "R3CurveRecord values_08");
#endif

typedef struct R3CurveHolder {
    u8 pad_00[0x10];               /* +0x00..+0x0f */
    float scale_10;                /* +0x10 */
    u8 pad_14[0x10];               /* +0x14..+0x23 */
    R3CurveRecord curve_24;        /* +0x24..+0x2f */
} R3CurveHolder;
#if __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(R3CurveHolder) == 0x30, "R3CurveHolder size");
_Static_assert(offsetof(R3CurveHolder, scale_10) == 0x10, "R3CurveHolder scale_10");
_Static_assert(offsetof(R3CurveHolder, curve_24) == 0x24, "R3CurveHolder curve_24");
#endif

/* Scaled lookup table views (holder +0x0c table, +0x14 scale block). */
typedef struct R3LookupTable {
    u8 pad_00[0x2a6];              /* +0x00..+0x2a5 */
    u16 entries_2A6[];             /* +0x2a6.. */
} R3LookupTable;

typedef struct R3ScaleFactor {
    u8 pad_00[8];                  /* +0x00..+0x07 */
    float scale_08;                /* +0x08 */
} R3ScaleFactor;
_Static_assert(sizeof(R3ScaleFactor) == 0x0c, "R3ScaleFactor size");
_Static_assert(offsetof(R3ScaleFactor, scale_08) == 0x08, "R3ScaleFactor scale_08");

typedef struct R3ScaledTableHolder {
    u8 pad_00[0x0c];               /* +0x00..+0x0b */
    GT_PTR32(R3LookupTable) table_0C;       /* +0x0c */
    u32 pad_10;                    /* +0x10 */
    GT_PTR32(R3ScaleFactor) scale_14;       /* +0x14 */
} R3ScaledTableHolder;
#if __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(R3ScaledTableHolder) == 0x18, "R3ScaledTableHolder size");
_Static_assert(offsetof(R3ScaledTableHolder, table_0C) == 0x0c, "R3ScaledTableHolder table_0C");
_Static_assert(offsetof(R3ScaledTableHolder, scale_14) == 0x14, "R3ScaledTableHolder scale_14");
#endif

/* Small widget/state record holding the bytes at +0x14 and +0x48. */
typedef struct R3WidgetState {
    u8 pad_00[0x14];
    u8 flag_14;
    u8 pad_15[0x33];
    u8 flag_48;
} R3WidgetState;
_Static_assert(offsetof(R3WidgetState, flag_14) == 0x14, "R3WidgetState flag_14");
_Static_assert(offsetof(R3WidgetState, flag_48) == 0x48, "R3WidgetState flag_48");

/* MUpdateContext: slot tables, cell grid and pool bounds (overlapping union views). */
typedef struct R3UpdateContext {
    union {
        struct {
            u8 pad_pool[0x74];
            u32 pool_74;
            u32 pool_78;
            u32 pool_7C;
            u32 pool_80;
        };
        struct {
            u8 pad_w8c[0x8c];
            u32 words_8C[32];
        };
        struct {
            u8 pad_w90[0x90];
            u32 words_90[32];
        };
        struct {
            u8 pad_cells[0x94];
            float cells_94[128];
        };
        struct {
            u8 pad_flags[0x14a];
            u8 flags_14A[32];
        };
        struct {
            u8 pad_bytes[0x154];
            u8 bytes_154[32];
        };
        struct {
            u8 pad_counters[0x156];
            u16 counters_156[32];
        };
        struct {
            u8 pad_slots[0x15c];
            u32 words_15C[32];
        };
        struct {
            u8 pad_range[0x174];
            s16 start_174;
            s16 span_176;
        };
        struct {
            u8 pad_tail[0x19c];
            u32 tail_words_19C[4];
            u32 pad_1AC;
            u32 count_1B0;
            u32 pad_1B4;
            u32 value_1B8;
            float value_1BC;
            float value_1C0;
        };
        struct {
            u8 pad_aux[0xA0];
            float value_A0;
            u8 pad_A4[0x1C];
            float value_C0;
            u8 pad_C4[0x104];
            float value_1C8;
            float value_1CC;
            float value_1D0;
            float value_1D4;
            u8 pad_1D8[0x30];
            float threshold_208;
            float value_20C;
        };
    };
} R3UpdateContext;
_Static_assert(offsetof(R3UpdateContext, pool_74) == 0x74, "R3UpdateContext pool_74");
_Static_assert(offsetof(R3UpdateContext, pool_78) == 0x78, "R3UpdateContext pool_78");
_Static_assert(offsetof(R3UpdateContext, pool_7C) == 0x7c, "R3UpdateContext pool_7C");
_Static_assert(offsetof(R3UpdateContext, pool_80) == 0x80, "R3UpdateContext pool_80");
_Static_assert(offsetof(R3UpdateContext, words_8C) == 0x8c, "R3UpdateContext words_8C");
_Static_assert(offsetof(R3UpdateContext, words_90) == 0x90, "R3UpdateContext words_90");
_Static_assert(offsetof(R3UpdateContext, cells_94) == 0x94, "R3UpdateContext cells_94");
_Static_assert(offsetof(R3UpdateContext, flags_14A) == 0x14a, "R3UpdateContext flags_14A");
_Static_assert(offsetof(R3UpdateContext, bytes_154) == 0x154, "R3UpdateContext bytes_154");
_Static_assert(offsetof(R3UpdateContext, counters_156) == 0x156, "R3UpdateContext counters_156");
_Static_assert(offsetof(R3UpdateContext, words_15C) == 0x15c, "R3UpdateContext words_15C");
_Static_assert(offsetof(R3UpdateContext, start_174) == 0x174, "R3UpdateContext start_174");
_Static_assert(offsetof(R3UpdateContext, span_176) == 0x176, "R3UpdateContext span_176");
_Static_assert(offsetof(R3UpdateContext, tail_words_19C) == 0x19c, "R3UpdateContext tail_words_19C");
_Static_assert(offsetof(R3UpdateContext, count_1B0) == 0x1b0, "R3UpdateContext count_1B0");
_Static_assert(offsetof(R3UpdateContext, value_1B8) == 0x1b8, "R3UpdateContext value_1B8");
_Static_assert(offsetof(R3UpdateContext, value_1BC) == 0x1bc, "R3UpdateContext value_1BC");
_Static_assert(offsetof(R3UpdateContext, value_1C0) == 0x1c0, "R3UpdateContext value_1C0");

/* Renderer binding sub-record written from the global renderer. */
typedef struct R3RenderBinding {
    u8 pad_00[0xac];
    u32 renderer_34;
    u32 renderer_38;
} R3RenderBinding;
_Static_assert(sizeof(R3RenderBinding) == 0xb4, "R3RenderBinding size");
_Static_assert(offsetof(R3RenderBinding, renderer_34) == 0xac, "R3RenderBinding renderer_34");
_Static_assert(offsetof(R3RenderBinding, renderer_38) == 0xb0, "R3RenderBinding renderer_38");

typedef struct R3Renderer {
    u8 pad_00[0x34];
    u32 value_34;
    u32 value_38;
    u8 pad_3C[0x1c];
    u32 flags_58;
} R3Renderer;
_Static_assert(sizeof(R3Renderer) == 0x5c, "R3Renderer size");
_Static_assert(offsetof(R3Renderer, value_34) == 0x34, "R3Renderer value_34");
_Static_assert(offsetof(R3Renderer, value_38) == 0x38, "R3Renderer value_38");
_Static_assert(offsetof(R3Renderer, flags_58) == 0x58, "R3Renderer flags_58");

/* 0x28-byte effect/environment settings record and its 0x84-byte state. */
typedef struct R3EnvSettings {
    u8 mode_00;
    u8 channel_01;
    u8 channel_02;
    u8 channel_03;
    u8 pad_04[4];
    u8 counter_08;
    u8 pad_09[7];
    u8 counter_10;
    u8 pad_11[7];
    u8 counter_18;
    u8 pad_19[7];
    u8 spring_20;
    u8 damper_21;
    u8 rest_22;
    u8 pad_23[5];
} R3EnvSettings;
_Static_assert(sizeof(R3EnvSettings) == 0x28, "R3EnvSettings size");
_Static_assert(offsetof(R3EnvSettings, channel_01) == 0x01, "R3EnvSettings channel_01");
_Static_assert(offsetof(R3EnvSettings, counter_08) == 0x08, "R3EnvSettings counter_08");
_Static_assert(offsetof(R3EnvSettings, counter_10) == 0x10, "R3EnvSettings counter_10");
_Static_assert(offsetof(R3EnvSettings, counter_18) == 0x18, "R3EnvSettings counter_18");
_Static_assert(offsetof(R3EnvSettings, spring_20) == 0x20, "R3EnvSettings spring_20");
_Static_assert(offsetof(R3EnvSettings, damper_21) == 0x21, "R3EnvSettings damper_21");
_Static_assert(offsetof(R3EnvSettings, rest_22) == 0x22, "R3EnvSettings rest_22");

typedef struct R3EnvState {
    u8 pad_00[0x78];
    float spring_78;
    float damper_7C;
    float rest_80;
} R3EnvState;
_Static_assert(sizeof(R3EnvState) == 0x84, "R3EnvState size");
_Static_assert(offsetof(R3EnvState, spring_78) == 0x78, "R3EnvState spring_78");
_Static_assert(offsetof(R3EnvState, damper_7C) == 0x7c, "R3EnvState damper_7C");
_Static_assert(offsetof(R3EnvState, rest_80) == 0x80, "R3EnvState rest_80");

/* Driver input record cleared/clamped by the 0x144ae4/0x144b78/0x144b54 leaves. */
typedef struct R3DriverInput {
    u8 byte_00;
    u8 byte_01;
    u8 byte_02;
    s8 mode_03;
    s16 steer_04;
    u8 byte_06;
    u8 byte_07;
    s16 pedal_08;
    s16 pedal_0A;
    s16 pedal_0C;
    s16 pedal_0E;
    s16 pedal_10;
    u8 reserved_12[4];
    u8 byte_16;
    u8 byte_17;
    u8 reserved_18[8];
} R3DriverInput;
_Static_assert(sizeof(R3DriverInput) == 0x20, "R3DriverInput size");
_Static_assert(offsetof(R3DriverInput, mode_03) == 0x03, "R3DriverInput mode_03");
_Static_assert(offsetof(R3DriverInput, steer_04) == 0x04, "R3DriverInput steer_04");
_Static_assert(offsetof(R3DriverInput, pedal_08) == 0x08, "R3DriverInput pedal_08");
_Static_assert(offsetof(R3DriverInput, pedal_10) == 0x10, "R3DriverInput pedal_10");
_Static_assert(offsetof(R3DriverInput, byte_16) == 0x16, "R3DriverInput byte_16");
_Static_assert(offsetof(R3DriverInput, byte_17) == 0x17, "R3DriverInput byte_17");

/* Setup record embedded at group+0x64 (flags at +0x68/+0x69). */
typedef struct __attribute__((packed)) R3CarSetupFlags {
    float value_00;                /* +0x00 */
    float value_04;                /* +0x04 */
    float values_08[6];            /* +0x08..+0x1f */
    u8 pad_20[0x30];               /* +0x20..+0x4f */
    float value_50;                /* +0x50 */
    float value_54;                /* +0x54 */
    float values_58[4];            /* +0x58..+0x67 */
    u8 flag_68;                    /* +0x68 */
    u8 flag_69;                    /* +0x69 */
} R3CarSetupFlags;
_Static_assert(sizeof(R3CarSetupFlags) == 0x6a, "R3CarSetupFlags size");
_Static_assert(offsetof(R3CarSetupFlags, value_00) == 0x00, "R3CarSetupFlags value_00");
_Static_assert(offsetof(R3CarSetupFlags, value_04) == 0x04, "R3CarSetupFlags value_04");
_Static_assert(offsetof(R3CarSetupFlags, value_50) == 0x50, "R3CarSetupFlags value_50");
_Static_assert(offsetof(R3CarSetupFlags, value_54) == 0x54, "R3CarSetupFlags value_54");
_Static_assert(offsetof(R3CarSetupFlags, flag_68) == 0x68, "R3CarSetupFlags flag_68");
_Static_assert(offsetof(R3CarSetupFlags, flag_69) == 0x69, "R3CarSetupFlags flag_69");
_Static_assert(offsetof(R3CarSetupFlags, values_08) == 0x08, "R3CarSetupFlags values_08");
_Static_assert(offsetof(R3CarSetupFlags, values_58) == 0x58, "R3CarSetupFlags values_58");

/* Wider owner view at car+0 (settings at +0x64, float at +0x228). */
typedef struct R3CarSettingsOwner {
    u8 pad_00[0x64];               /* +0x00..+0x63 */
    R3CarSetupFlags settings_64;   /* +0x64..+0xcd */
    u8 pad_CE[0x15a];              /* +0xce..+0x227 */
    float value_228;               /* +0x228 */
} R3CarSettingsOwner;
_Static_assert(sizeof(R3CarSettingsOwner) == 0x22c, "R3CarSettingsOwner size");
_Static_assert(offsetof(R3CarSettingsOwner, value_228) == 0x228, "R3CarSettingsOwner value_228");

/* Race group record holding the mode word at +0xdc and its timer block. */
typedef struct R3RaceGroup {
    u8 pad_00[0x08];
    s32 count_08;
    u8 flag_0C;
    u8 pad_0D[3];
    u8 pad_10[0x10];
    u32 flag_20;
    u32 word_24;
    u32 word_28;
    u32 words_2C[12];
    u32 tag_5C;
    u8 pad_60[4];
    R3CarSetupFlags setup_64;
    u8 pad_CE[0x0e];
    u32 mode_DC;
    u8 pad_E0[4];
} R3RaceGroup;
_Static_assert(sizeof(R3RaceGroup) == 0xe4, "R3RaceGroup size");
_Static_assert(offsetof(R3RaceGroup, flag_0C) == 0x0c, "R3RaceGroup flag_0C");
_Static_assert(offsetof(R3RaceGroup, flag_20) == 0x20, "R3RaceGroup flag_20");
_Static_assert(offsetof(R3RaceGroup, word_24) == 0x24, "R3RaceGroup word_24");
_Static_assert(offsetof(R3RaceGroup, word_28) == 0x28, "R3RaceGroup word_28");
_Static_assert(offsetof(R3RaceGroup, words_2C) == 0x2c, "R3RaceGroup words_2C");
_Static_assert(offsetof(R3RaceGroup, tag_5C) == 0x5c, "R3RaceGroup tag_5C");
_Static_assert(offsetof(R3RaceGroup, setup_64) == 0x64, "R3RaceGroup setup_64");
_Static_assert(offsetof(R3RaceGroup, mode_DC) == 0xdc, "R3RaceGroup mode_DC");

/* 0x6a-byte tuning record cleared by the 0x15a63c leaf. */
typedef struct R3CarTuneRecord {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0C;
    u32 field_10;
    u32 field_14;
    u32 field_18;
    u32 field_1C;
    u32 field_20;
    u32 field_24;
    u32 field_28;
    u32 field_2C;
    u32 field_30;
    u32 field_34;
    u32 field_38;
    u32 field_3C;
    u32 field_40;
    u32 field_44;
    u32 field_48;
    u32 field_4C;
    u32 field_50;
    u32 field_54;
    u32 field_58;
    u32 field_5C;
    u32 field_60;
    u32 field_64;
    u8 flag_68;
    u8 flag_69;
    u8 pad_6A[2];
} R3CarTuneRecord;
_Static_assert(sizeof(R3CarTuneRecord) == 0x6c, "R3CarTuneRecord size");
_Static_assert(offsetof(R3CarTuneRecord, field_40) == 0x40, "R3CarTuneRecord field_40");
_Static_assert(offsetof(R3CarTuneRecord, field_60) == 0x60, "R3CarTuneRecord field_60");
_Static_assert(offsetof(R3CarTuneRecord, field_64) == 0x64, "R3CarTuneRecord field_64");
_Static_assert(offsetof(R3CarTuneRecord, flag_68) == 0x68, "R3CarTuneRecord flag_68");
_Static_assert(offsetof(R3CarTuneRecord, flag_69) == 0x69, "R3CarTuneRecord flag_69");

/* Pair record read by the 0x15e4fc leaf (+0 and +8). */
typedef struct R3WordPair {
    u32 first_00;
    u32 pad_04;
    u32 third_08;
    u32 pad_0C;
} R3WordPair;
_Static_assert(sizeof(R3WordPair) == 0x10, "R3WordPair size");
_Static_assert(offsetof(R3WordPair, third_08) == 0x08, "R3WordPair third_08");

/* 0x38-byte transform/tuning record (kind +0x2d, flags +0x2f). */
typedef struct R3TransformRecord {
    float matrix_00[8];
    float scale_20;
    u32 mask_24;
    u16 half_28;
    u16 half_2A;
    u8 byte_2C;
    u8 kind_2D;
    u8 byte_2E;
    u8 flags_2F;
    u32 tag_30;
    u32 tag_34;
} R3TransformRecord;
_Static_assert(sizeof(R3TransformRecord) == 0x38, "R3TransformRecord size");
_Static_assert(offsetof(R3TransformRecord, scale_20) == 0x20, "R3TransformRecord scale_20");
_Static_assert(offsetof(R3TransformRecord, mask_24) == 0x24, "R3TransformRecord mask_24");
_Static_assert(offsetof(R3TransformRecord, half_28) == 0x28, "R3TransformRecord half_28");
_Static_assert(offsetof(R3TransformRecord, kind_2D) == 0x2d, "R3TransformRecord kind_2D");
_Static_assert(offsetof(R3TransformRecord, flags_2F) == 0x2f, "R3TransformRecord flags_2F");
_Static_assert(offsetof(R3TransformRecord, tag_30) == 0x30, "R3TransformRecord tag_30");

/* 16-byte gearbox configuration defaults record. */
typedef struct R3GearConfig16 {
    u8 mode_00;
    u8 flag_01;
    u8 auto_shift_02;
    u8 flag_03;
    u8 option_04;
    u8 option_05;
    u8 flag_06;
    u8 flag_07;
    u8 flag_08;
    u8 flag_09;
    u8 mask_0A;
    u8 flag_0B;
    u8 flag_0C;
    u8 flag_0D;
    u8 flag_0E;
    u8 flag_0F;
} R3GearConfig16;
_Static_assert(sizeof(R3GearConfig16) == 0x10, "R3GearConfig16 size");

/* Torque curve descriptor table at 0x08CF2990 (three threshold floats). */
typedef struct R3TorqueCurveTable {
    u8 pad_00[0x78];
    float gain_78;
    float threshold_7C;
    float threshold_80;
} R3TorqueCurveTable;
_Static_assert(sizeof(R3TorqueCurveTable) == 0x84, "R3TorqueCurveTable size");
_Static_assert(offsetof(R3TorqueCurveTable, gain_78) == 0x78, "R3TorqueCurveTable gain_78");
_Static_assert(offsetof(R3TorqueCurveTable, threshold_7C) == 0x7c, "R3TorqueCurveTable threshold_7C");
_Static_assert(offsetof(R3TorqueCurveTable, threshold_80) == 0x80, "R3TorqueCurveTable threshold_80");

/* -------------------------------------------------------------------------- */
/* Older generic views still used by readable leaf files                       */
/* -------------------------------------------------------------------------- */

/* Sub-record at race record +0x2028 (returned by 0x155180). */
typedef struct R3RaceSubRecord {
    u32 word_00;                   /* +0x00 */
    u32 word_04;                   /* +0x04 */
    u8 pad_08[0x30];               /* +0x08..+0x37 */
    u32 word_38;                   /* +0x38 */
    u32 word_3C;                   /* +0x3c */
    u8 pad_40[0x34];               /* +0x40..+0x73 */
    u8 byte_74;                    /* +0x74 */
    u8 pad_75;                     /* +0x75 */
    u8 byte_76;                    /* +0x76 */
    u8 pad_77;                     /* +0x77 */
    u8 byte_78;                    /* +0x78 */
    u8 pad_79[3];                  /* +0x79..+0x7b */
    u32 words_7C[3];               /* +0x7c..+0x87 */
    u32 pad_88;                    /* +0x88..+0x8b */
    u32 words_8C[3];               /* +0x8c..+0x97 */
    u8 pad_98[4];                  /* +0x98..+0x9b */
    u32 word_9C;                   /* +0x9c */
    u32 word_A0;                   /* +0xa0 */
    u32 word_A4;                   /* +0xa4 */
    u32 word_A8;                   /* +0xa8 */
    u32 word_AC;                   /* +0xac */
    u32 word_B0;                   /* +0xb0 */
    u32 word_B4;                   /* +0xb4 */
    u32 word_B8;                   /* +0xb8 */
    u32 word_BC;                   /* +0xbc */
    u32 word_C0;                   /* +0xc0 */
    u32 word_C4;                   /* +0xc4 */
    u32 word_C8;                   /* +0xc8 */
    u32 word_CC;                   /* +0xcc */
    u32 word_D0;                   /* +0xd0 */
    u8 pad_D4[4];                  /* +0xd4..+0xd7 */
} R3RaceSubRecord;
_Static_assert(sizeof(R3RaceSubRecord) == 0xd8, "R3RaceSubRecord size");
_Static_assert(offsetof(R3RaceSubRecord, word_00) == 0x00, "R3RaceSubRecord word_00");
_Static_assert(offsetof(R3RaceSubRecord, word_38) == 0x38, "R3RaceSubRecord word_38");
_Static_assert(offsetof(R3RaceSubRecord, word_3C) == 0x3c, "R3RaceSubRecord word_3C");
_Static_assert(offsetof(R3RaceSubRecord, byte_74) == 0x74, "R3RaceSubRecord byte_74");
_Static_assert(offsetof(R3RaceSubRecord, byte_76) == 0x76, "R3RaceSubRecord byte_76");
_Static_assert(offsetof(R3RaceSubRecord, byte_78) == 0x78, "R3RaceSubRecord byte_78");
_Static_assert(offsetof(R3RaceSubRecord, word_9C) == 0x9c, "R3RaceSubRecord word_9C");
_Static_assert(offsetof(R3RaceSubRecord, word_A0) == 0xa0, "R3RaceSubRecord word_A0");
_Static_assert(offsetof(R3RaceSubRecord, word_A4) == 0xa4, "R3RaceSubRecord word_A4");
_Static_assert(offsetof(R3RaceSubRecord, word_A8) == 0xa8, "R3RaceSubRecord word_A8");
_Static_assert(offsetof(R3RaceSubRecord, word_D0) == 0xd0, "R3RaceSubRecord word_D0");

/* Race car simulation record entry (stride 0x2100, built by 0x148d28, read via 0x148f40). */
struct R3RaceCarRecord;
typedef void (*GtFn_R3RaceRecordVtable_destroy_00)(struct R3RaceCarRecord *);
typedef struct R3RaceRecordVtable {
    GT_FNPTR32(GtFn_R3RaceRecordVtable_destroy_00) destroy_00;
} R3RaceRecordVtable;
typedef struct R3RaceCarRecord {
    union {
        u32 pad_00;                /* +0x00 */
        GT_PTR32(const R3RaceRecordVtable) vtbl_00; /* +0x00 */
    };
    u32 word_04;                   /* +0x04 */
    u32 word_08;                   /* +0x08 */
    u8 field_0C[0x14a0];           /* +0x0c..+0x14ab */
    u8 field_14AC[0x34];           /* +0x14ac..+0x14df */
    u8 input_copy_14E0[0x990];     /* +0x14e0..+0x1e6f copy target of 0x1496d0 */
    u8 wheel_geometry_1E70[0xe0];  /* +0x1e70..+0x1f4f 4 x 0x38 wheel block */
    u8 state_1F50[0xb0];           /* +0x1f50..+0x1fff */
    u8 field_2000[0x10];           /* +0x2000..+0x200f */
    R3CarHolder field_2010;        /* +0x2010..+0x2027 embedded car holder */
    R3RaceSubRecord sub_2028;      /* +0x2028..+0x20ff */
} R3RaceCarRecord;
#if __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(R3RaceCarRecord) == 0x2100, "R3RaceCarRecord size");
_Static_assert(offsetof(R3RaceCarRecord, word_04) == 0x04, "R3RaceCarRecord word_04");
_Static_assert(offsetof(R3RaceCarRecord, word_08) == 0x08, "R3RaceCarRecord word_08");
_Static_assert(offsetof(R3RaceCarRecord, field_0C) == 0x0c, "R3RaceCarRecord field_0C");
_Static_assert(offsetof(R3RaceCarRecord, field_14AC) == 0x14ac, "R3RaceCarRecord field_14AC");
_Static_assert(offsetof(R3RaceCarRecord, input_copy_14E0) == 0x14e0, "R3RaceCarRecord input_copy_14E0");
_Static_assert(offsetof(R3RaceCarRecord, wheel_geometry_1E70) == 0x1e70, "R3RaceCarRecord wheel_geometry_1E70");
_Static_assert(offsetof(R3RaceCarRecord, state_1F50) == 0x1f50, "R3RaceCarRecord state_1F50");
_Static_assert(offsetof(R3RaceCarRecord, field_2000) == 0x2000, "R3RaceCarRecord field_2000");
_Static_assert(offsetof(R3RaceCarRecord, field_2010) == 0x2010, "R3RaceCarRecord field_2010");
_Static_assert(offsetof(R3RaceCarRecord, sub_2028) == 0x2028, "R3RaceCarRecord sub_2028");
#endif

/* Per-wheel vector record (stride 0x24, array at holder+0x14 + 0x20). */
typedef struct R3WheelVectorData {
    float x_00;                    /* +0x00 */
    float y_04;                    /* +0x04 */
    u8 pad_08[4];                  /* +0x08..+0x0b */
    float value_0C;                /* +0x0c */
    float value_10;                /* +0x10 */
    float value_14;                /* +0x14 */
    u8 pad_18[4];                  /* +0x18..+0x1b */
    float value_1C;                /* +0x1c */
    u8 byte_20;                    /* +0x20 */
    u8 flag_21;                    /* +0x21 */
    u8 pad_22[2];                  /* +0x22..+0x23 */
} R3WheelVectorData;
_Static_assert(sizeof(R3WheelVectorData) == 0x24, "R3WheelVectorData size");
_Static_assert(offsetof(R3WheelVectorData, y_04) == 0x04, "R3WheelVectorData y_04");
_Static_assert(offsetof(R3WheelVectorData, value_0C) == 0x0c, "R3WheelVectorData value_0C");
_Static_assert(offsetof(R3WheelVectorData, value_10) == 0x10, "R3WheelVectorData value_10");
_Static_assert(offsetof(R3WheelVectorData, value_1C) == 0x1c, "R3WheelVectorData value_1C");
_Static_assert(offsetof(R3WheelVectorData, flag_21) == 0x21, "R3WheelVectorData flag_21");

struct R3WheelVectorArray {
    u8 pad_00[8];                  /* +0x00..+0x07 */
    float value_08;                /* +0x08 */
    union {
        u8 pad_0C[0x14];           /* +0x0c..+0x1f */
        struct {
            u8 pad_0C_lo[8];       /* +0x0c..+0x13 */
            u32 bits_14[3];        /* +0x14..+0x1f */
        };
    };
    R3WheelVectorData elements[];  /* +0x20.. */
};
_Static_assert(offsetof(R3WheelVectorArray, value_08) == 0x08, "R3WheelVectorArray value_08");
_Static_assert(offsetof(R3WheelVectorArray, elements) == 0x20, "R3WheelVectorArray elements");

/* MTransform matrix block scaled by 0x179704. */
typedef struct R3MTransform {
    u8 pad_00[0x14];               /* +0x00..+0x13 */
    float value_14;                /* +0x14 */
    float value_18;                /* +0x18 */
    u8 pad_1C[4];                  /* +0x1c..+0x1f */
    float value_20;                /* +0x20 */
    float value_24;                /* +0x24 */
} R3MTransform;
_Static_assert(sizeof(R3MTransform) == 0x28, "R3MTransform size");
_Static_assert(offsetof(R3MTransform, value_14) == 0x14, "R3MTransform value_14");
_Static_assert(offsetof(R3MTransform, value_18) == 0x18, "R3MTransform value_18");
_Static_assert(offsetof(R3MTransform, value_20) == 0x20, "R3MTransform value_20");
_Static_assert(offsetof(R3MTransform, value_24) == 0x24, "R3MTransform value_24");

/* Holder with the owner pointer at +0x08. */
typedef struct R3LeafOwner {
    u8 pad0[0x08];
    GT_PTR32(R3CarPhysics) owner;
} R3LeafOwner;
#if __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(R3LeafOwner) == 0x0C, "R3LeafOwner size");
#endif

/* Holder with an array pointer at +0x10 (wheel configuration array). */
typedef struct R3LeafArrayHolder {
    u8 pad0[0x10];
    GT_PTR32(R3WheelConfig) array;
} R3LeafArrayHolder;
#if __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(R3LeafArrayHolder) == 0x14, "R3LeafArrayHolder size");
#endif

/* Holder with a record pointer at +0x0C (static car spec block). */
typedef struct R3LeafRecHolder {
    u8 pad0[0x0C];
    GT_PTR32(R3CarSpec) record;
} R3LeafRecHolder;
#if __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(R3LeafRecHolder) == 0x10, "R3LeafRecHolder size");
#endif

/* Holder with an object pointer at +0x0C. */
typedef struct R3LeafOwnerC {
    u8 pad0[0x0C];
    GT_PTR32(R3CarSpec) object;
} R3LeafOwnerC;
#if __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(R3LeafOwnerC) == 0x10, "R3LeafOwnerC size");
#endif

/* Slot-list builder view: dest pointer at +0, count at +4, zeros at +8/+0C. */
typedef struct R3LeafSlotList {
    GT_PTR32(u32) dest;
    s32 count;
    u32 field_08;
    u32 field_0c;
} R3LeafSlotList;
#if __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(R3LeafSlotList) == 0x10, "R3LeafSlotList size");
_Static_assert(offsetof(R3LeafSlotList, count) == 0x4, "R3LeafSlotList count");
#endif

/* Holder for the "allowed" property family: object pointer at +0x80, floats and flags. */
typedef struct R3LeafAllowed {
    u8 pad0[0x80];
    GT_PTR32(R3AllowedTarget) object;
    u8 pad_84[0x24];
    float f_a8;
    u8 pad_ac[0x0C];
    float f_b8;
    u8 pad_bc[0x08];
    float f_c4;
    float f_c8;
    u8 pad_cc[0x14];
    u32 flags_e0;
    u32 flags_e4;
} R3LeafAllowed;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R3LeafAllowed, object) == 0x80, "R3LeafAllowed object");
_Static_assert(offsetof(R3LeafAllowed, f_a8) == 0xA8, "R3LeafAllowed f_a8");
_Static_assert(offsetof(R3LeafAllowed, f_b8) == 0xB8, "R3LeafAllowed f_b8");
_Static_assert(offsetof(R3LeafAllowed, f_c4) == 0xC4, "R3LeafAllowed f_c4");
_Static_assert(offsetof(R3LeafAllowed, f_c8) == 0xC8, "R3LeafAllowed f_c8");
_Static_assert(offsetof(R3LeafAllowed, flags_e0) == 0xE0, "R3LeafAllowed flags_e0");
_Static_assert(offsetof(R3LeafAllowed, flags_e4) == 0xE4, "R3LeafAllowed flags_e4");
#endif

/* Object whose first word is a vtable pointer. */
typedef struct R3VtblObj {
    GT_PTR32(const void) vtbl;
} R3VtblObj;

extern GT_PTR32(R3Renderer) r3_global_004f28e8;    /* 0x08CF68E8 renderer pointer global */

/* Holder with owner pointer at +0x08 and setup pointer at +0x0C. */
typedef struct R3LeafStateSetup {
    u8 pad0[0x08];
    GT_PTR32(R3CarPhysics) owner;
    GT_PTR32(R3CarSpec) setup;
} R3LeafStateSetup;
#if __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(R3LeafStateSetup) == 0x10, "R3LeafStateSetup size");
_Static_assert(offsetof(R3LeafStateSetup, owner) == 0x08, "R3LeafStateSetup owner");
_Static_assert(offsetof(R3LeafStateSetup, setup) == 0x0C, "R3LeafStateSetup setup");
#endif

/* Holder with the wheel-vector array pointer at +0x14. */
typedef struct R3WheelVectorHolder {
    u8 pad0[0x14];
    GT_PTR32(R3WheelVectorArray) array;
} R3WheelVectorHolder;
#if __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(R3WheelVectorHolder) == 0x18, "R3WheelVectorHolder size");
_Static_assert(offsetof(R3WheelVectorHolder, array) == 0x14, "R3WheelVectorHolder array");
#endif

/* Race packet callback installed at +0x1c (vtable method +0x08: notify(object, index, payload)). */
typedef struct R3RaceCallback R3RaceCallback;
typedef struct R3RaceCallbackVtable R3RaceCallbackVtable;
typedef void (*R3RaceNotifyFn)(R3RaceCallback *object, u32 index, u8 *payload);
struct R3RaceCallbackVtable {
    u8 pad_00[8];
    GT_FNPTR32(R3RaceNotifyFn) notify_08;
};
struct R3RaceCallback {
    GT_PTR32(const R3RaceCallbackVtable) vtbl_00;
};
_Static_assert(offsetof(R3RaceCallbackVtable, notify_08) == 0x08, "R3RaceCallbackVtable notify_08");

/* Holder with a race-record array pointer at +0x04, controller at +0x10, recorder at +0x18. */
typedef struct R3WorldController R3WorldController;
typedef struct R3WorldRecorder R3WorldRecorder;
typedef struct R3LeafArray4 {
    u32 pad0;
    GT_PTR32(R3RaceCarRecord) array;
    s32 count;
    u8 pad_0C[4];
    GT_PTR32(R3WorldController) controller_10;
    u8 pad_14[4];
    GT_PTR32(R3WorldRecorder) recorder_18;
    GT_PTR32(R3RaceCallback) callback_1C;
    u32 field_20;
    u32 field_24;
} R3LeafArray4;
#if __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(R3LeafArray4) == 0x28, "R3LeafArray4 size");
_Static_assert(offsetof(R3LeafArray4, array) == 0x04, "R3LeafArray4 array");
_Static_assert(offsetof(R3LeafArray4, count) == 0x08, "R3LeafArray4 count");
_Static_assert(offsetof(R3LeafArray4, controller_10) == 0x10, "R3LeafArray4 controller_10");
_Static_assert(offsetof(R3LeafArray4, recorder_18) == 0x18, "R3LeafArray4 recorder_18");
_Static_assert(offsetof(R3LeafArray4, callback_1C) == 0x1c, "R3LeafArray4 callback_1C");
_Static_assert(offsetof(R3LeafArray4, field_24) == 0x24, "R3LeafArray4 field_24");
#endif

#ifdef __SIZEOF_POINTER__
#if __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(GT_PTR32(void)) == 4, "32-bit guest pointer");
#endif
#endif

typedef struct R3WindowState {
    u8 pad_00[0x150];
    u16 half_150;
    u8 pad_152[3];
    u8 byte_155;
    u8 pad_156[2];
} R3WindowState;
_Static_assert(sizeof(R3WindowState) == 0x158, "R3WindowState size");
_Static_assert(offsetof(R3WindowState, half_150) == 0x150, "R3WindowState half_150");
_Static_assert(offsetof(R3WindowState, byte_155) == 0x155, "R3WindowState byte_155");

typedef struct R3CallArgs {
    GT_PTR32(R3LeafArray4) self_00;
    u32 pad_04;
    GT_PTR32(const u8) second_08;
} R3CallArgs;
#if __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(R3CallArgs) == 0x0c, "R3CallArgs size");
_Static_assert(offsetof(R3CallArgs, self_00) == 0x00, "R3CallArgs self_00");
_Static_assert(offsetof(R3CallArgs, second_08) == 0x08, "R3CallArgs second_08");
#endif

/* Shape ramp parameters read by 0x147ff4. */
typedef struct R3ShapeParams {
    u8 pad_00[0xdb];               /* +0x00..+0xda */
    u8 byte_DB;                    /* +0xdb */
    float value_DC;                /* +0xdc */
    float value_E0;                /* +0xe0 */
} R3ShapeParams;
_Static_assert(sizeof(R3ShapeParams) == 0xe4, "R3ShapeParams size");
_Static_assert(offsetof(R3ShapeParams, byte_DB) == 0xdb, "R3ShapeParams byte_DB");
_Static_assert(offsetof(R3ShapeParams, value_DC) == 0xdc, "R3ShapeParams value_DC");
_Static_assert(offsetof(R3ShapeParams, value_E0) == 0xe0, "R3ShapeParams value_E0");

typedef struct R3GridObject {
    u8 pad_00[0xd4];
    s16 limit_D4[2];               /* +0xd4..+0xd7 */
    s8 mode_D8[2];                 /* +0xd8..+0xd9 */
    u8 pad_DA[0x0a];               /* +0xda..+0xe3 */
    float weight_E4[2];            /* +0xe4..+0xeb */
    u8 pad_EC[8];                  /* +0xec..+0xf3 */
    float peak_F4[2];              /* +0xf4..+0xfb */
    float limit_FC;                /* +0xfc */
} R3GridObject;
_Static_assert(sizeof(R3GridObject) == 0x100, "R3GridObject size");
_Static_assert(offsetof(R3GridObject, limit_D4) == 0xd4, "R3GridObject limit_D4");
_Static_assert(offsetof(R3GridObject, mode_D8) == 0xd8, "R3GridObject mode_D8");
_Static_assert(offsetof(R3GridObject, weight_E4) == 0xe4, "R3GridObject weight_E4");
_Static_assert(offsetof(R3GridObject, peak_F4) == 0xf4, "R3GridObject peak_F4");
_Static_assert(offsetof(R3GridObject, limit_FC) == 0xfc, "R3GridObject limit_FC");

typedef struct R3RecordBody {
    u8 pad_00[0x270];
    u8 byte_270;
} R3RecordBody;
_Static_assert(offsetof(R3RecordBody, byte_270) == 0x270, "R3RecordBody byte_270");

typedef struct R3ByteFractionRow {
    u32 whole;
    float first;
    float second;
} R3ByteFractionRow;
typedef struct R3ByteFractionTable {
    R3ByteFractionRow rows[4];
} R3ByteFractionTable;
_Static_assert(sizeof(R3ByteFractionRow) == 0x0c, "R3ByteFractionRow size");
_Static_assert(sizeof(R3ByteFractionTable) == 0x30, "R3ByteFractionTable size");

typedef struct R3HeatConstTable {
    float value_00;
    float value_04;
    float value_08;
    float value_0C;
} R3HeatConstTable;
_Static_assert(sizeof(R3HeatConstTable) == 0x10, "R3HeatConstTable size");

typedef struct R3HalfPair {
    u16 first_00;
    u16 second_02;
} R3HalfPair;
_Static_assert(sizeof(R3HalfPair) == 4, "R3HalfPair size");
_Static_assert(offsetof(R3HalfPair, second_02) == 2, "R3HalfPair second_02");

typedef struct R3Pair168 {
    u8 pad_00[0x168];
    u8 bytes_168[2];
} R3Pair168;
_Static_assert(offsetof(R3Pair168, bytes_168) == 0x168, "R3Pair168 bytes_168");

typedef struct R3StateA30 {
    u8 byte_00;
    u8 pad_01[0x11];
    u8 byte_12;
} R3StateA30;
_Static_assert(offsetof(R3StateA30, byte_00) == 0x00, "R3StateA30 byte_00");
_Static_assert(offsetof(R3StateA30, byte_12) == 0x12, "R3StateA30 byte_12");

typedef struct R3ColdBlock {
    u8 pad_00[0x0c];               /* +0x00..+0x0b */
    float first_curve_0C[8];       /* +0x0c..+0x2b */
    float second_curve_2C[8];      /* +0x2c..+0x4b */
    float factor_4C;               /* +0x4c */
    float pair_a_50[2];            /* +0x50..+0x57 */
    float pair_b_58[2];            /* +0x58..+0x5f */
    float pair_c_60[2];            /* +0x60..+0x67 */
    float singles_68[3];           /* +0x68..+0x73 */
    float curve_74[24];            /* +0x74..+0xd3 */
    float recip_D4[24];            /* +0xd4..+0x133 */
    float tenth_134;               /* +0x134 */
    float percent_138;             /* +0x138 */
    float reciprocal_13C[2];       /* +0x13c..+0x143 */
    float permille_144;            /* +0x144 */
    float curve_148[24];           /* +0x148..+0x1a7 */
    float scale_1A8[24];           /* +0x1a8..+0x207 */
    float omega_208[24];           /* +0x208..+0x267 */
    u8 flag_268[24];               /* +0x268..+0x27f */
    u8 flag_280[24];               /* +0x280..+0x297 */
} R3ColdBlock;
_Static_assert(offsetof(R3ColdBlock, first_curve_0C) == 0x0c, "R3ColdBlock first_curve_0C");
_Static_assert(offsetof(R3ColdBlock, factor_4C) == 0x4c, "R3ColdBlock factor_4C");
_Static_assert(offsetof(R3ColdBlock, curve_74) == 0x74, "R3ColdBlock curve_74");
_Static_assert(offsetof(R3ColdBlock, tenth_134) == 0x134, "R3ColdBlock tenth_134");
_Static_assert(offsetof(R3ColdBlock, curve_148) == 0x148, "R3ColdBlock curve_148");
_Static_assert(offsetof(R3ColdBlock, omega_208) == 0x208, "R3ColdBlock omega_208");
_Static_assert(offsetof(R3ColdBlock, flag_268) == 0x268, "R3ColdBlock flag_268");
_Static_assert(offsetof(R3ColdBlock, flag_280) == 0x280, "R3ColdBlock flag_280");

/* Cold-start holder written by 0x1426a0: init byte, block at +4, rates at +0x29c. */
typedef struct R3ColdStart {
    u8 initialized_00;
    u8 pad_01[3];
    R3ColdBlock block_04;
    float rates_29C[5];
} R3ColdStart;
_Static_assert(sizeof(R3ColdBlock) == 0x298, "R3ColdBlock size");
_Static_assert(offsetof(R3ColdStart, block_04) == 0x04, "R3ColdStart block_04");
_Static_assert(offsetof(R3ColdStart, rates_29C) == 0x29c, "R3ColdStart rates_29C");

/* -------------------------------------------------------------------------- */
/* EBOOT data (address suffix = ELF VA; build links to LOAD + VA)               */
/* -------------------------------------------------------------------------- */
extern const R3TorqueCurveTable r3_hot_table_004ee990[]; /* 0x08CF2990 runtime torque curve table */
extern u32 r3_global_0056550c;           /* 0x08D6950C runtime flag word */
extern const R3FloatPair r3_hot_data_004da098; /* 0x08CDE098 runtime float pair */
extern const float r3_hot_data_004ef544; /* 0x08CF3544 runtime float */
extern const float r3_hot_data_004ef548; /* 0x08CF3548 runtime float */
extern const u8 r3_hot_data_004da508[]; /* 0x08CDE508 runtime byte table */
extern u32 r3_global_004ef5a0;           /* 0x08CF35A0 runtime flag word */
extern u32 r3_global_004ef5c4;           /* 0x08CF35C4 runtime word */
extern u32 r3_global_004ef5c8;           /* 0x08CF35C8 runtime word */
extern u32 r3_global_004ef5cc;           /* 0x08CF35CC runtime flag word */
extern u32 r3_global_004ef5dc;           /* 0x08CF35DC runtime flag word */
extern const u8 r3_hot_data_004da130[];  /* 0x08CDE130 runtime kind table 2 */
extern const u8 r3_hot_data_004da148[];  /* 0x08CDE148 runtime kind table */
extern const u8 r3_hot_data_004da194[];  /* 0x08CDE194 runtime shift-light bands */
extern u32 r3_global_004ef664;           /* 0x08CF3664 runtime counter */

/* -------------------------------------------------------------------------- */
/* External callees (original EBOOT addresses in the symbol suffix)            */
/* -------------------------------------------------------------------------- */
extern const u8 r3_vtable_004ca0f8[]; /* 0x08CCE0F8 runtime vtable */
R3WheelState *r3_fn_00151300(const R3CarHolder *self, u32 index); /* 0x00151300 */
R3WheelConfig *r3_fn_00138780(const R3CarHolder *self, u32 index); /* 0x00138780 */
float r3_fn_001519c4(const R3CarHolder *self);       /* 0x001519C4 */
R3ChassisValues *r3_fn_001511b0(const R3CarHolder *self); /* 0x001511B0 */
R3RaceSubRecord *r3_fn_00155180(const R3LeafArray4 *self, u32 index); /* 0x00155180 */
u32 r3_fn_001548f0(const R3CarHolder *self);           /* 0x001548F0 */
float r3_fn_001428c0(float value, const R3CurveRecord *record); /* 0x001428C0 */
u32 r3_fn_0015aa38(const R3CarSetupFlags *self);       /* 0x0015AA38 */
u32 r3_fn_0015aa44(const R3CarSetupFlags *self);       /* 0x0015AA44 */
u32 r3_fn_0015d468(R3WidgetState *self);               /* 0x0015D468 */
u32 r3_fn_00154904(const R3CarHolder *self);           /* 0x00154904 */
u32 r3_fn_0015759c(const R3CarHolder *self);           /* 0x0015759C */
void r3_fn_0015b174(R3CarHolder *self, float *out);    /* 0x0015B174 */
void r3_fn_00152758(float x, const R3CarHolder *self); /* 0x00152758 */
float r3_fn_00345d7c(float value);                     /* 0x00345D7C sqrt */
u8 r3_fn_0015d474(const R3WidgetState *self);         /* 0x0015D474 */
s32 r3_fn_00332170(const void *a, const void *b, u32 length); /* 0x00332170 memcmp */
float r3_fn_00152098(float x, const R3CarHolder *self); /* 0x00152098 */
float r3_fn_00151f44(float x, const R3CarHolder *self); /* 0x00151F44 */
u32 r3_fn_00162174(const void *self);              /* 0x00162174 */
u32 r3_fn_001630dc(const void *self);              /* 0x001630DC */
u32 r3_fn_00163124(const void *self);              /* 0x00163124 */
u32 r3_fn_00162434(const void *self);              /* 0x00162434 */
u32 r3_fn_00162370(const void *self);              /* 0x00162370 */
float r3_fn_001631fc(const void *self);            /* 0x001631FC */
float r3_fn_00163234(const void *self);            /* 0x00163234 */
R3SceneNode *r3_fn_00164a38(const R3SceneNode *self);  /* 0x00164A38 */
R3SceneNode *r3_fn_00164e68(const R3SceneNode *self);  /* 0x00164E68 */
R3RaceCarRecord *r3_fn_00148f40(const R3LeafArray4 *self, u32 index); /* 0x00148F40 */
R3CarHolder *r3_fn_00148ff8(const R3LeafArray4 *self, u32 index); /* 0x00148FF8 */
u32 r3_fn_00142708(const void *self, void *out);       /* 0x00142708 */
void r3_fn_00146734(float *out, u32 count, const float *xs, const float *ys, u32 mode, u32 extra); /* 0x00146734 */
void r3_fn_001498AC(float *out_pair, float angle); /* 0x001498AC */
float r3_fn_001384f0(const float *angle); /* 0x001384F0 */
float r3_fn_0013c60c(const void *a, const void *b); /* 0x0013C60C */

extern const s8 r3_hot_data_004eeae8[]; /* 0x08CF2AE8 runtime signed byte table */
extern const s8 r3_hot_data_004eeaf0[]; /* 0x08CF2AF0 runtime signed byte table */
extern u8 r3_global_004eebec;           /* 0x08CF2BEC runtime global */
extern const float r3_hot_data_004eeec4; /* 0x08CF2EC4 runtime float */
extern const u8 r3_hot_data_004da092;   /* 0x08CDE092 runtime byte */
extern R3ByteFractionTable r3_hot_data_004eef54; /* 0x08CF2F54 runtime fraction table */
extern R3HeatConstTable r3_hot_data_004ef430;    /* 0x08CF3430 runtime heat constants */
extern const float r3_hot_data_004eeea4; /* 0x08CF2EA4 runtime float */
extern const float r3_hot_data_004eeea8; /* 0x08CF2EA8 runtime float */
extern const float r3_hot_data_004eeeb8; /* 0x08CF2EB8 runtime float */
extern const float r3_hot_data_004eeebc; /* 0x08CF2EBC runtime float */
extern const float r3_hot_data_004eeaf8[]; /* 0x08CF2AF8 runtime float table */
extern float r3_hot_data_004eef2c[];   /* 0x08CF2F2C runtime reciprocal table */
extern const u8 r3_hot_data_004da1b4[];  /* 0x08CDE1B4 runtime gear table source */
extern u8 r3_hot_data_004da4f0[];        /* 0x08CDE4F0 runtime flash table bytes */
extern const u8 r3_hot_data_004da4f8[];  /* 0x08CDE4F8 runtime flash source bytes */
extern u8 r3_global_004ef5ec;            /* 0x08CF35EC runtime flag byte */
void r3_fn_00332018(void *dst, u32 value, u32 size); /* 0x00332018 memset */
void r3_fn_003458ac(float angle, float *out0, float *out1); /* 0x003458AC sin/cos */
float r3_fn_0013854c(const float *angle); /* 0x0013854C angle wrap */
u32 r3_fn_0013ab40(R3GearProfile *self); /* 0x0013AB40 */
u32 r3_fn_0013aca4(const R3CarHolder *self); /* 0x0013ACA4 */
void r3_fn_0013ca98(R3CarHolder *self, u32 index); /* 0x0013CA98 */
u32 r3_fn_001404f8(const R3CarHolder *self, s32 slot, u32 *out1, u32 *out2); /* 0x001404F8 */
u32 r3_fn_00149050(R3RaceGroup *self); /* 0x00149050 */
void r3_fn_001531e0(float *out); /* 0x001531E0 */
void r3_fn_0015ba54(void *block, u32 value); /* 0x0015BA54 */
u32 r3_fn_00140388(u32 value, u32 a, u32 b, u32 c); /* 0x00140388 */
u32 r3_fn_00140588(const R3CarHolder *self); /* 0x00140588 */
u32 r3_fn_00144170(const void *self); /* 0x00144170 */
u32 r3_fn_001459f8(const R3CarSetup *self); /* 0x001459F8 */
void r3_fn_001454d4(void *self, u32 second, void *out, u32 zero); /* 0x001454D4 */
void r3_fn_00145730(u32 n, void *in, void *a_out, void *b_out); /* 0x00145730 */
float r3_fn_00148178(R3GridObject *self, u32 x, u32 y, float *out); /* 0x00148178 */
u8 *r3_fn_00148f58(const R3LeafArray4 *self, u32 index); /* 0x00148F58 */
u8 *r3_fn_00149018(const R3LeafArray4 *self, u32 index); /* 0x00149018 */
u32 r3_fn_00149074(const R3RaceGroup *self); /* 0x00149074 */
R3CarSubBlock *r3_fn_00141ecc(R3CarHolder *self); /* 0x00141ECC */
void r3_fn_0015145c(R3CarHolder *self); /* 0x0015145C */
u32 r3_fn_001517ac(R3CarHolder *self); /* 0x001517AC */
u32 r3_fn_00157ba4(R3GearProfile *self); /* 0x00157BA4 */
u32 r3_fn_00140378(R3CarSetup *self); /* 0x00140378 */
void r3_fn_001403bc(u8 *a, u8 *b); /* 0x001403BC */
u64 r3_fn_001405d8(R3CarHolder *self, s32 kind); /* 0x001405D8 */
void r3_fn_001435f0(void); /* 0x001435F0 */
float r3_fn_00143b98(R3CarHolder *self); /* 0x00143B98 */
void r3_fn_00143b44(R3CarHolder *self, float value); /* 0x00143B44 */
float r3_fn_0014b130(u32 value); /* 0x0014B130 */
u32 r3_fn_0014c64c(u32 value); /* 0x0014C64C */
void r3_fn_0014d8f4(R3HalfPair *self, u32 value); /* 0x0014D8F4 */
void r3_fn_0014d904(R3HalfPair *self, u32 value); /* 0x0014D904 */
R3TyreSlot *r3_fn_0013e68c(R3CarSpec *self, s32 row, s32 column); /* 0x0013E68C */
float r3_fn_00146520(R3CarHolder *self); /* 0x00146520 */
u8 *r3_fn_00148f78(const R3LeafArray4 *self, u32 index); /* 0x00148F78 */
float r3_fn_00145d40(R3CarHolder *self); /* 0x00145D40 */
void r3_fn_00142698(u8 *self); /* 0x00142698 */
void r3_fn_00154c18(R3LeafArray4 *self, u32 value); /* 0x00154C18 */
void r3_fn_001527c0(void *item); /* 0x001527C0 */
void r3_fn_00142d80(void *item); /* 0x00142D80 */
void r3_fn_00148e2c(void *self); /* 0x00148E2C */
void r3_fn_00360654(void *self); /* 0x00360654 operator delete */
void r3_fn_00154d48(R3LeafArray4 *self, u32 index); /* 0x00154D48 */
void r3_fn_00155ee4(R3LeafArray4 *self, u32 index); /* 0x00155EE4 */
void r3_fn_00154324(void *out); /* 0x00154324 */
void r3_fn_0015b174(R3CarHolder *self, float *out); /* 0x0015B174 */
float r3_fn_00154410(R3CarHolder *self, u32 index); /* 0x00154410 */
void r3_fn_00150870(R3CarHolder *self); /* 0x00150870 */
void r3_fn_00138f04(R3CarHolder *self); /* 0x00138F04 */
void r3_fn_001399ac(R3CarHolder *self); /* 0x001399AC */
void r3_fn_0013a0fc(R3CarHolder *self); /* 0x0013A0FC */
void r3_fn_00138bcc(R3CarHolder *self); /* 0x00138BCC */
void r3_fn_00138804(R3CarHolder *self); /* 0x00138804 */
void r3_fn_00137e1c(R3CarHolder *self, void *out); /* 0x00137E1C */
void r3_fn_00137b3c(R3CarHolder *self); /* 0x00137B3C */
void r3_fn_00137494(R3CarHolder *self); /* 0x00137494 */
void r3_fn_001383e4(void *a, void *b, void *c, void *d, void *e, void *f); /* 0x001383E4 */
void r3_fn_00141f6c(R3CarHolder *self, u32 value); /* 0x00141F6C */
void r3_fn_00142130(R3CarHolder *self); /* 0x00142130 */
void r3_fn_00152b20(R3CarHolder *self); /* 0x00152B20 */
void r3_fn_0014b1c8(void *out, const void *source, u32 one); /* 0x0014B1C8 */
void r3_fn_001507a0(R3CarHolder *self); /* 0x001507A0 */
void r3_fn_0015069c(R3CarHolder *self); /* 0x0015069C */

/* -------------------------------------------------------------------------- */
/* Function prototypes                                                         */
/* -------------------------------------------------------------------------- */
float leaf_00136764_entry_start_blend(const R3CarHolder *self, u32 index);
void leaf_001369cc_suspension_terms(R3EnvState *self, const R3EnvSettings *setup);
float leaf_00136d80_suspension_ratio(R3CarHolder *self, float *out_x, float *out_abs, float *out_pos, float *out_neg, float *out_scaled);
float leaf_00136e60_state_level_value(R3CarHolder *self, u32 *level, float *scale, s32 *x, s32 *y);
void leaf_00138320_gear_level_limits(R3LeafRecHolder *self, u32 *flag, u32 *a, u32 *b, u32 *c);
R3TyreSlot *leaf_0013e68c_slot_from_table(R3CarSpec *self, s32 row, s32 column);
u32 leaf_001408ac_default_slot_set(R3CarHolder *self, s32 index, u32 value);
u32 leaf_00141628_constant_one(void);
void leaf_00141654_state_copy_534(R3CarPhysics *self);
R3CarSubBlock *leaf_00141ecc_state_owner_plus_4d0(R3CarHolder *self);
void leaf_00141ee8_state_clear_724_728(R3CarHolder *self);
void leaf_00144ae4_record_clear_flags(R3DriverInput *self);
void leaf_00144b78_pedals_clamp(R3DriverInput *self);
u32 leaf_001459f8_is_byte_158_nine(R3CarSetup *self);
u32 leaf_00145a08_is_byte_281_nine(R3CarSpec *self);
void leaf_00145ac4_state_clear_low_block(R3CarPhysics *self);
void leaf_00145dc4_state_load_half_594(R3CarHolder *self);
void leaf_00147efc_settings_defaults(R3GearConfig16 *self);
R3RaceCarRecord *leaf_00148f40_array2100_entry(R3LeafArray4 *self, s32 index);
u8 *leaf_00148f98_array2100_plus_14e0(R3LeafArray4 *self, u32 index);
u8 *leaf_00148fd8_array2100_plus_1f50(R3LeafArray4 *self, u32 index);
u32 leaf_00149040_record_byte_c(R3RaceGroup *self);
u32 leaf_00149050_mode_map(R3RaceGroup *self);
u32 leaf_001496c8_constant_2448(void);
void leaf_0014c3e0_blend_pair_750(R3LeafOwner *self);
void leaf_0014e5d4_owner_store_byte_5(R3CarHolder *self, u32 value);
void leaf_001505bc_record_reset(R3TransformRecord *self);
u32 leaf_00150618_kind_remap(R3TransformRecord *self);
u32 leaf_00150670_kind_table_lookup(R3TransformRecord *self);
u32 leaf_00150688_kind_table2_lookup(u32 unused, u32 index);
void leaf_001511e0_vector_from_14(R3Object14Holder *self, float *out);
u32 leaf_00151208_object_value_nonzero(R3LeafOwnerC *self);
float leaf_0015123c_object_float_0(R3LeafOwnerC *self);
float leaf_00151248_object_float_4(R3LeafOwnerC *self);
float leaf_00151254_object_float_8(R3LeafOwnerC *self);
float leaf_00151260_object_float_68(R3LeafOwnerC *self);
float leaf_0015126c_object_float_140(R3LeafOwnerC *self);
float leaf_00151284_object_float_148(R3LeafOwnerC *self);
void leaf_00151290_vector_from_70(R3SpecHolderC *self, float *out);
float leaf_001512b4_object_float_sum_0_70(R3LeafOwnerC *self);
float leaf_001512c8_object_float_diff_4_70(R3LeafOwnerC *self);
float leaf_001512dc_object_float_8(R3LeafOwnerC *self);
float leaf_001512e8_object_float_C(R3LeafOwnerC *self);
u32 leaf_001512f4_owner_byte_0(R3CarHolder *self);
R3WheelState *leaf_00151300_entry_at(R3CarHolder *self, u32 index);
float leaf_001519d0_blend_108_18(float x, const R3CarHolder *self);
float leaf_00151ed8_blend_30_14(float x, const R3CarHolder *self);
float leaf_00151f44_blend_2c_10(float x, const R3CarHolder *self);
float leaf_00151fb0_blend_28_0c(float x, const R3CarHolder *self);
float leaf_00152338_blend_40_owner_708(float x, const R3CarHolder *self);
float leaf_001523a0_blend_44_owner_70c(float x, const R3CarHolder *self);
float leaf_00152408_blend_3c_owner_704(float x, const R3CarHolder *self);
float leaf_00151bc0_blend_b8_indexed(float x, const R3CarHolder *self, u32 index);
float leaf_00151c44_blend_a8_indexed(float x, const R3CarHolder *self, u32 index);
float leaf_00151cc8_blend_88_indexed(float x, const R3CarHolder *self, u32 index);
float leaf_00151d4c_blend_68_indexed(float x, const R3CarHolder *self, u32 index);
float leaf_00151dd0_blend_58_indexed(float x, const R3CarHolder *self, u32 index);
float leaf_00151e54_blend_78_indexed(float x, const R3CarHolder *self, u32 index);
float leaf_00151a3c_blend_f8_indexed(float x, const R3CarHolder *self, u32 index);
const void *leaf_00151ad0_blend_three_vector(float x, R3CarHolder *self, float *out, u32 index);
float leaf_0015201c_blend_24_08(float x, const R3CarHolder *self);
float leaf_00152098_blend_20_04(float x, const R3CarHolder *self);
float leaf_00152104_blend_difference(float x, const R3CarHolder *self);
float leaf_00152184_blend_1c_00(float x, const R3CarHolder *self);
float leaf_00152200_blend_34_owner_6fc(float x, const R3CarHolder *self);
float leaf_00152268_blend_38_owner_700(float x, const R3CarHolder *self);
float leaf_001522d0_blend_3c_owner_704(float x, const R3CarHolder *self);
float leaf_00152470_blend_10c_owner_758(float x, const R3CarHolder *self);
void leaf_00152540_write_chassis_vectors(R3CarHolder *self);
R3RaceSubRecord *leaf_00155180_subrecord_entry(R3LeafArray4 *self, u32 index);
void leaf_00155f1c_stage_select(R3LeafArray4 *self, s32 index);
float leaf_00155ac0_speed_scale_x(float x, const R3CarHolder *self);
float leaf_00155b0c_speed_scale_y(float x, const R3CarHolder *self);
typedef struct R3Block32 {
    u8 bytes[0x20];
} R3Block32;
_Static_assert(sizeof(R3Block32) == 0x20, "R3Block32 size");
u32 leaf_0015432c_blocks_equal(const R3Block32 *a, const R3Block32 *b);
u32 leaf_0015d468_set_flag_14(R3WidgetState *self);
u32 leaf_0015d4a8_flag_or_check(const R3WidgetState *self);
u32 leaf_0015aa50_setup_flag_any(const R3CarSetupFlags *self);
u32 leaf_001556d4_subrecord_byte78_decrement(R3LeafArray4 *self, u32 index);
void leaf_00156004_subrecord_byte76_cycle(R3LeafArray4 *self, s32 index);
u32 leaf_00154904_available_car_flag(const R3CarHolder *self);
u32 leaf_0015d47c_mark_flag_14_48(R3WidgetState *self);
float leaf_0015b0f8_scaled_curve(float value, R3CurveHolder *self);
float leaf_00154940_car_float_77c(const R3CarHolder *self);
float leaf_00154aa0_car_float_778(const R3CarHolder *self);
void leaf_0015b41c_push_car_history(R3CarHolder *self);
void leaf_001556b0_subrecord_byte78_two(R3LeafArray4 *self, u32 index);
void leaf_00152758_set_wheel_84(float x, const R3CarHolder *self);
void leaf_001527b4_set_owner_538(float x, R3CarHolder *self);
u32 leaf_001580c8_wheels_nonzero(const R3CarHolder *self);
u32 leaf_00159cb8_scaled_table_2b4(const R3ScaledTableHolder *self, u32 index);
u32 leaf_00159d1c_scaled_table_2a6(const R3ScaledTableHolder *self, u32 index);
void leaf_001531e0_init_rates(float *out);
u32 leaf_001575b0_get_float_780(const R3CarHolder *self, float *out);
u32 leaf_0015760c_get_float_77c(const R3CarHolder *self, float *out);
u32 leaf_00157b08_car_flag_active(const R3CarHolder *self);
u32 leaf_00157668_get_car_state(const R3CarHolder *self, float *out784, float *out788, u32 *out5c4, u32 *out5c8);
u32 leaf_001552bc_subrecord_progress(R3LeafArray4 *self, u32 index, s32 *outA, s32 *outB, s32 *outC);
void leaf_00154b94_set_car_flag_780(R3CarHolder *self, u32 on);
void leaf_00157b58_set_car_word_778(R3CarHolder *self, u32 on);
u32 leaf_00157abc_clear_car_words_77c_788(const R3CarHolder *self);
void leaf_00155ee4_stage_select_1(R3LeafArray4 *self, s32 index);
void leaf_0015cef0_update_wheel_magnitudes(R3CarHolder *self);
float leaf_00151334_object_float_714(R3LeafOwner *self);
u32 leaf_0015134c_object_byte_5f8(R3CarHolder *self);
void leaf_00151358_vector_from_6cc(R3CarHolder *self, float *out);
u32 leaf_00151380_owner_flag_f(R3CarHolder *self);
u32 leaf_0015141c_owner_byte_733(R3CarHolder *self);
void leaf_0015145c_frame_rate_period(R3LeafOwner *self);
void leaf_00145984_state_level_thresholds(R3LeafStateSetup *self, u32 keep_level);
float leaf_0015149c_object_float_4f4(R3LeafOwner *self);
R3WheelVectorData *leaf_001514a8_array24_entry(R3WheelVectorHolder *self, u32 index);
u32 leaf_00151760_owner_gear_is_second(R3CarHolder *self);
u32 leaf_00151774_owner_flag_or_low(R3CarHolder *self);
u32 leaf_001517bc_owner_flag_74b_bit2(R3CarHolder *self);
u32 leaf_0015187c_object_byte_730(R3CarHolder *self);
u32 leaf_00151888_object_byte_731(R3CarHolder *self);
u32 leaf_0015189c_owner_entry_above_quarter(R3LeafOwner *self);
float leaf_001518c8_steering_input(R3CarHolder *self, u8 *gear_mode);
float leaf_00151960_object_float_530(R3LeafOwner *self);
float leaf_0015196c_object_float_538(R3LeafOwner *self);
float leaf_00151978_object_float_534(R3LeafOwner *self);
float leaf_00151984_object_float_5a4(R3LeafOwner *self);
u32 leaf_00151990_owner_climb_positive(R3LeafOwner *self);
void leaf_001519b8_owner_store_4fc(float value, R3LeafOwner *self);
u32 leaf_00152530_owner_byte2_set(R3CarHolder *self);
void leaf_00153044_shift_light(float rpm, R3CarSpec *spec, s32 gear);
float leaf_0015311c_shift_light_state(R3LeafStateSetup *self, u32 *out);
void leaf_00153148_clear_shift_light_flag(R3CarHolder *self);
u32 leaf_00153154_update_shift_light_flag(R3CarHolder *self);
float leaf_00142c58_ratio_328(float x, R3CarSpec *self, s32 index);
u32 leaf_00144170_record_270_is_seven(R3SpecHolderC *self);
float leaf_001524d8_owner_float_6b8(R3LeafOwner *self);
float leaf_001524e4_owner_float_6b4(R3LeafOwner *self);
float leaf_001524f0_owner_float_6bc(R3LeafOwner *self);
float leaf_001524fc_owner_float_720(R3LeafOwner *self);
void leaf_00179704_scale_two_floats(float sx, float sy, R3MTransform *m);
void leaf_0017f440_copy_renderer_fields(R3RenderBinding *self);
void leaf_00153b18_owner_clear_60e(R3CarHolder *self);
void leaf_001542f8_state_reset_fields(R3CarSubBlock *self);
void leaf_001548bc_record_kind6_action(R3LeafStateSetup *self);
void leaf_00154be4_record_clear_24(R3RaceGroup *self);
u32 leaf_0015758c_is_byte1_seven(R3CarSetup *self);
u32 leaf_0015759c_record_byte52_seven(R3SpecHolderC *self);
u32 leaf_00157ba4_is_byte11_one(R3GearProfile *self);
u32 leaf_00157bb4_is_byte11_two(R3GearProfile *self);
u32 leaf_00157bc4_is_byte11_one_or_two(R3GearProfile *self);
void leaf_00159cac_owner_store_5f8(R3CarHolder *self, u32 value);
void leaf_0015a63c_record_clear_100(R3CarTuneRecord *self);
u32 leaf_0015aa38_self_byte68_set(R3CarSetupFlags *self);
u32 leaf_0015aa44_self_byte69_set(R3CarSetupFlags *self);
void leaf_0015ada0_scaled_pair_13d0(R3CarSpec *self, float *out);
float leaf_0015cfa4_half_signed(const R3Object14 *self, s32 mode);
float leaf_0015cfd4_row_float_minus_value(float unused_first, float value, R3CarSpec *self, s32 index);
void leaf_0015d058_slots_build(R3LeafSlotList *self, u32 source, u32 *dest, s32 count);
u32 leaf_0015e4ec_identity(u32 value);
u32 leaf_0015e4f4_plus_eight(u32 value);
u32 leaf_0015e4fc_any_word_set(const R3WordPair *self);
u32 leaf_0015fd70_atomic_counter_next(void);
u32 leaf_00161bd4_flags_bits_21_22(R3SceneNode *self);
void leaf_0016201c_flags_low_set(R3SceneNode *self, u32 on);
void leaf_00162040_flags_bits_21_22_set(R3SceneNode *self, u32 value);
u32 leaf_001620e8_flags_bit3(R3SceneNode *self);
u32 leaf_00162168_flags_e4_bit0(R3SceneNode *self);
void leaf_001621b8_store_if_allowed_c4(float value, R3LeafAllowed *self);
void leaf_00162204_store_if_allowed_cc(float value, R3LeafAllowed *self);
void leaf_00162250_allowed_bit_11(R3LeafAllowed *self, u32 on);
void leaf_001622a4_allowed_bit_10(R3LeafAllowed *self, u32 on);
void leaf_001623bc_allowed_pair_64_256(R3LeafAllowed *self, u32 on);
void leaf_00162480_allowed_bit_7(R3LeafAllowed *self, u32 on);
void leaf_001625bc_allowed_bit_6(R3LeafAllowed *self, u32 on);
void leaf_001626f8_allowed_field_4_3(R3LeafAllowed *self, u32 value);
void leaf_00162758_allowed_field_3_1(R3LeafAllowed *self, u32 value);
void leaf_001627b8_allowed_field_2_1(R3LeafAllowed *self, u32 value);
void leaf_001629c0_allowed_half_2e(R3LeafAllowed *self, u32 value);
void leaf_00162a18_allowed_half_2c(R3LeafAllowed *self, u32 value);
void leaf_00162a70_allowed_half_2a(R3LeafAllowed *self, u32 value);
void leaf_00162ac8_allowed_half_28(R3LeafAllowed *self, u32 value);
u32 leaf_00162fb0_style_bit0(R3LeafAllowed *self);
u32 leaf_00162fec_style_bit1(R3LeafAllowed *self);
u32 leaf_00163028_style_bit2(R3LeafAllowed *self);
u32 leaf_00163064_style_bit3(R3LeafAllowed *self);
u32 leaf_001630a0_style_bits_4_mask3(R3LeafAllowed *self);
void leaf_0016326c_two_bytes_outputs(R3LeafAllowed *self, u8 *out1, u8 *out2);
void leaf_001632c8_two_bytes_outputs_b(R3LeafAllowed *self, u8 *out1, u8 *out2);
void leaf_00163380_two_float_outputs(R3LeafAllowed *self, float *out1, float *out2);
u32 leaf_001633dc_clear_flag_e4_bit2(R3SceneNode *self);
u32 leaf_001633f4_clear_flag_e4_bit4(R3SceneNode *self);
void leaf_00163510_store_and_flag_c4(float value, R3LeafAllowed *self);
void leaf_00163538_store_clamped_c8(float value, R3LeafAllowed *self);
void leaf_0016455c_store_and_flag_a8(float value, R3LeafAllowed *self);
void leaf_001645bc_store_and_flag_b8(float value, R3LeafAllowed *self);
R3SceneNode *leaf_00164a98_first_ancestor_a38(R3SceneNode *self);
u32 leaf_00164c38_flags_nibble_match(R3SceneNode *self);
u32 leaf_00164de4_propagate_flag_e4_bit3(R3SceneNode *self);
R3SceneNode *leaf_00164e70_first_ancestor_e68(R3SceneNode *self);
void leaf_00164ed8_state_assign_a4_a8(R3SceneNode *self, const R3FloatPair *v);
void leaf_00164f20_state_assign_b4_b8(R3SceneNode *self, const R3FloatPair *v);
void leaf_0016fcc4_store_byte14_one(R3WidgetState *self);
u32 leaf_00173270_word_8c_index(R3UpdateContext *self, u32 index);
u32 leaf_00173280_word_90_index(R3UpdateContext *self, u32 index);
void leaf_00173358_set_word_8c_index(R3UpdateContext *self, u32 index, u32 value);
void leaf_00173368_set_float_cell(float value, R3UpdateContext *self, u32 row, u32 col);
void leaf_00173390_slot_clear(R3UpdateContext *self, u32 index);
s32 leaf_001733a8_slot_byte_signed(R3UpdateContext *self, u32 index, s32 offset);
u32 leaf_0017356c_slot_advance(R3UpdateContext *self, u32 index);
u32 leaf_001735b8_word_15c_index(R3UpdateContext *self, u32 index);
void leaf_001735c8_set_word_15c_index(R3UpdateContext *self, u32 index, u32 value);
u32 leaf_001748a8_pointer_delta(R3UpdateContext *self);
void leaf_00179548_set_vtable_e0f8(R3VtblObj *self);
u32 leaf_00136814_blend_table_reset(R3EnvSettings *self, u32 reset);
u32 leaf_00136e44_state_clear_740(R3CarHolder *self);
u32 leaf_00136ef8_state_timer_decrement(R3CarHolder *self);
R3WheelConfig *leaf_00138780_array38_entry(R3LeafArrayHolder *self, u32 index);
u32 leaf_0013ab08_gear_band_from_rpm(R3GearProfile *self);
u32 leaf_0013ab40_gear_is_third(R3GearProfile *self);
s32 leaf_0013c60c_angle_difference(const void *a, const void *b);
void leaf_001383e4_axis_rotation_matrix(R3TripleFloat *x_axis, R3TripleFloat *y_axis, R3TripleFloat *z_axis,
                                        const float *angle_x, const float *angle_y, const float *angle_z);
float leaf_0013854c_angle_wrap(const float *angle);
float leaf_0013860c_angle_difference(const float *a, const float *b);
u32 leaf_0013aca4_gear_mode_ready(const R3CarHolder *self);
void leaf_001403bc_clamp_byte_pair(u8 *a, u8 *b);
void leaf_00140484_average_preset_slots(R3CarHolder *self);
u32 leaf_00140588_can_select_slot(const R3CarHolder *self);
void leaf_00142598_solve_rotation_rates(R3CarHolder *self);
void leaf_001426a0_cold_start_block(R3ColdStart *self, u32 a1, u32 a2, u32 a3);
void leaf_00144184_clear_active_flag(R3CarHolder *self);
void leaf_001441b8_reset_car_record(R3CarHolder *self);
u8 *leaf_00145af4_entry_plus_2000(const R3CallArgs *args);
u8 *leaf_00148f58_record_plus_0c(const R3LeafArray4 *self, u32 index);
u8 *leaf_00148fb8_array2100_plus_14e0(const R3LeafArray4 *self, u32 index);
R3CarHolder *leaf_00148ff8_array2100_plus_2010(const R3LeafArray4 *self, u32 index);
u8 *leaf_00149018_array2100_plus_2000(const R3LeafArray4 *self, u32 index);
float leaf_00148240_grid_value_bounded(R3GridObject *self, u32 x, u32 y, float *out);
u32 leaf_001491ec_activate_slot(R3LeafArray4 *world, u32 index);
u32 leaf_001495a0_mark_slot_used(R3LeafArray4 *world, u32 index);
void leaf_00151490_store_4f0_and_update(R3CarHolder *self, float value);
u32 leaf_001514c8_gear_selector_char(R3CarHolder *self);
u32 leaf_00151540_gear_state_ready(R3CarHolder *self);
void leaf_0014b158_init_reciprocal_table(void);
void leaf_00149ad0_reset_list(R3LeafArray4 *self, u32 value);
void leaf_00155f54_clear_records(R3LeafArray4 *self, u32 index);
u32 leaf_0014924c_deactivate_slot(R3LeafArray4 *world, u32 index);
float leaf_00147f60_curve_pair(const R3CurveRecord *self, float x);
float leaf_00147ff4_shape_scale(float param_1, float param_2, R3ShapeParams *param_3);
void leaf_0015b3bc_advance_history(R3CarHolder *self);
void leaf_00152dc8_update_all(R3CarHolder *self);
void leaf_0015461c_update_spring(R3CarHolder *self);
u32 leaf_00140418_compare_and_remap(R3CarSetup *self);
float leaf_001406c0_result_by_slot(R3CarHolder *self, float value);
void leaf_001499a0_apply_record_to_entry(const R3LeafArray4 *self, u32 index, const u8 *record);
void leaf_00150870_update_wheels(R3CarHolder *self);

#endif
