#ifndef C2R3_BULK_H
#define C2R3_BULK_H

/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "../include/gt_types.h"

#define r8u_abs(x) ((x) < 0.0f ? -(x) : (x))

typedef struct R8uV0018544c_0 R8uV0018544c_0;
struct R8uV0018544c_0 {
    u8 pad_0[480];
    s32 f_1e0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0018549c_0 R8uV0018549c_0;
struct R8uV0018549c_0 {
    u8 pad_0[480];
    s32 f_1e0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV001854e4_0 R8uV001854e4_0;
struct R8uV001854e4_0 {
    u8 pad_0[480];
    s32 f_1e0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0018552c_0 R8uV0018552c_0;
struct R8uV0018552c_0 {
    u8 pad_0[412];
    u32 f_19c;
    u8 pad_1a0[20];
    u8 f_1b4;
    u8 pad_1b5[43];
    s32 f_1e0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV001860cc_0 R8uV001860cc_0;
struct R8uV001860cc_0 {
    u8 pad_0[412];
    u32 f_19c;
    u8 pad_1a0[20];
    u8 f_1b4;
    u8 pad_1b5[43];
    s32 f_1e0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00186a8c_0 R8uV00186a8c_0;
struct R8uV00186a8c_0 {
    u8 pad_0[20];
    s32 f_14;
} __attribute__((packed, aligned(4)));
typedef struct R8uV001895a0_0 R8uV001895a0_0;
struct R8uV001895a0_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
    u8 pad_3c[180];
    GT_PTR32(void) f_f0;
    u8 pad_f4[44];
    GT_PTR32(void) f_120;
    u8 pad_124[152];
    u32 f_1bc;
    u32 f_1c0;
    u32 f_1c4;
    u8 pad_1c8[12];
    u32 f_1d4;
    u32 f_1d8;
    u32 f_1dc;
    u8 pad_1e0[20];
    GT_PTR32(void) f_1f4;
} __attribute__((packed, aligned(4)));
typedef struct R8uV001896d8_0 R8uV001896d8_0;
struct R8uV001896d8_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
    u8 pad_3c[180];
    GT_PTR32(void) f_f0;
    u8 pad_f4[44];
    GT_PTR32(void) f_120;
    u8 pad_124[152];
    u32 f_1bc;
    u32 f_1c0;
    u32 f_1c4;
    u8 pad_1c8[12];
    u32 f_1d4;
    u32 f_1d8;
    u32 f_1dc;
    u8 pad_1e0[20];
    GT_PTR32(void) f_1f4;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00189854_0 R8uV00189854_0;
struct R8uV00189854_0 {
    u8 pad_0[1192];
    s32 f_4a8;
    s32 f_4ac;
    u8 pad_4b0[12];
    s32 f_4bc;
    u8 f_4c0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00189910_0 R8uV00189910_0;
typedef struct R8uV00189910_1 R8uV00189910_1;
struct R8uV00189910_0 {
    u8 pad_0[1212];
    u32 f_4bc;
    u8 f_4c0;
} __attribute__((packed, aligned(4)));
struct R8uV00189910_1 {
    u8 pad_0[40];
    s32 f_28;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0018bf88_0 R8uV0018bf88_0;
struct R8uV0018bf88_0 {
    u8 pad_0[20];
    s32 f_14;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0018c00c_1 R8uV0018c00c_1;
struct R8uV0018c00c_1 {
    u8 pad_0[224];
    u32 f_e0;
    u8 pad_e4[60];
    u32 f_120;
    u8 pad_124[66];
    u8 f_166;
    u8 pad_167[1];
    u8 f_168;
    u8 pad_169[3];
    u32 f_16c;
    u8 pad_170[132];
    u8 f_1f4;
    u8 pad_1f5[43];
    u32 f_220;
    u32 f_224;
    u8 pad_228[640];
    u32 f_4a8;
    u32 f_4ac;
    u32 f_4b0;
    u32 f_4b4;
    u32 f_4b8;
    u32 f_4bc;
    u8 f_4c0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0018d490_0 R8uV0018d490_0;
struct R8uV0018d490_0 {
    s32 f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0018e8a0_0 R8uV0018e8a0_0;
struct R8uV0018e8a0_0 {
    u8 pad_0[244];
    s32 f_f4;
    u8 pad_f8[40];
    s32 f_120;
    s32 f_124;
    s32 f_128;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0018f0f8_0 R8uV0018f0f8_0;
struct R8uV0018f0f8_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
    u8 pad_3c[240];
    u32 f_12c;
    u32 f_130;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0018f15c_0 R8uV0018f15c_0;
struct R8uV0018f15c_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
    u8 pad_3c[240];
    u32 f_12c;
    u32 f_130;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0018f1c0_0 R8uV0018f1c0_0;
struct R8uV0018f1c0_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
    u8 pad_3c[240];
    u32 f_12c;
    u32 f_130;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0018f480_0 R8uV0018f480_0;
struct R8uV0018f480_0 {
    u8 pad_0[324];
    s32 f_144;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0018f668_0 R8uV0018f668_0;
typedef struct R8uV0018f668_1 R8uV0018f668_1;
struct R8uV0018f668_0 {
    u8 pad_0[4];
    s32 f_4;
} __attribute__((packed, aligned(4)));
struct R8uV0018f668_1 {
    u8 pad_0[324];
    GT_PTR32(R8uV0018f668_0) f_144;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0018f9d4_0 R8uV0018f9d4_0;
typedef struct R8uV0018f9d4_1 R8uV0018f9d4_1;
struct R8uV0018f9d4_0 {
    u8 pad_0[244];
    s32 f_f4;
    u8 pad_f8[40];
    s32 f_120;
    u8 pad_124[20];
    u32 f_138;
    s32 f_13c;
    s32 f_140;
} __attribute__((packed, aligned(4)));
struct R8uV0018f9d4_1 {
    s32 f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0018fecc_0 R8uV0018fecc_0;
struct R8uV0018fecc_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
    u8 pad_3c[264];
    u32 f_144;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0018ff1c_0 R8uV0018ff1c_0;
struct R8uV0018ff1c_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
    u8 pad_3c[264];
    u32 f_144;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0018ff6c_0 R8uV0018ff6c_0;
struct R8uV0018ff6c_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
    u8 pad_3c[264];
    u32 f_144;
} __attribute__((packed, aligned(4)));
typedef struct R8uV001901f0_0 R8uV001901f0_0;
struct R8uV001901f0_0 {
    u8 pad_0[20];
    s32 f_14;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00190d78_0 R8uV00190d78_0;
struct R8uV00190d78_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00190dc4_0 R8uV00190dc4_0;
struct R8uV00190dc4_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00190e10_0 R8uV00190e10_0;
struct R8uV00190e10_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
} __attribute__((packed, aligned(4)));
typedef struct R8uV001919d4_0 R8uV001919d4_0;
struct R8uV001919d4_0 {
    u8 pad_0[20];
    s32 f_14;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00191cb8_0 R8uV00191cb8_0;
struct R8uV00191cb8_0 {
    u8 pad_0[308];
    float f_134;
    u8 pad_138[12];
    float f_144;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00191d30_0 R8uV00191d30_0;
struct R8uV00191d30_0 {
    u8 pad_0[312];
    float f_138;
    u8 pad_13c[12];
    float f_148;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00192200_0 R8uV00192200_0;
struct R8uV00192200_0 {
    u8 pad_0[300];
    u32 f_12c;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00192250_0 R8uV00192250_0;
struct R8uV00192250_0 {
    u8 pad_0[288];
    u32 f_120;
} __attribute__((packed, aligned(4)));
typedef struct R8uV001922b8_0 R8uV001922b8_0;
typedef struct R8uV001922b8_1 R8uV001922b8_1;
struct R8uV001922b8_0 {
    u8 pad_0[288];
    u32 f_120;
} __attribute__((packed, aligned(4)));
struct R8uV001922b8_1 {
    u32 f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00192308_0 R8uV00192308_0;
struct R8uV00192308_0 {
    u8 pad_0[376];
    u32 f_178;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00192354_0 R8uV00192354_0;
struct R8uV00192354_0 {
    u8 pad_0[376];
    u32 f_178;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0019239c_0 R8uV0019239c_0;
struct R8uV0019239c_0 {
    u8 pad_0[300];
    u32 f_12c;
} __attribute__((packed, aligned(4)));
typedef struct R8uV001925f0_0 R8uV001925f0_0;
struct R8uV001925f0_0 {
    u8 pad_0[304];
    u32 f_130;
    u32 f_134;
    u32 f_138;
    u8 pad_13c[8];
    float f_144;
    float f_148;
} __attribute__((packed, aligned(4)));
typedef struct R8uV001929bc_0 R8uV001929bc_0;
struct R8uV001929bc_0 {
    u8 pad_0[304];
    u32 f_130;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00192a18_0 R8uV00192a18_0;
typedef struct R8uV00192a18_1 R8uV00192a18_1;
struct R8uV00192a18_0 {
    u32 f_0;
    u32 f_4;
} __attribute__((packed, aligned(4)));
struct R8uV00192a18_1 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
    u32 f_14;
    u32 f_18;
    u32 f_1c;
} __attribute__((packed, aligned(4)));
typedef struct R8uV001938c8_0 R8uV001938c8_0;
struct R8uV001938c8_0 {
    u8 pad_0[20];
    s32 f_14;
} __attribute__((packed, aligned(4)));
typedef struct R8uV001956b8_0 R8uV001956b8_0;
typedef struct R8uV001956b8_1 R8uV001956b8_1;
struct R8uV001956b8_0 {
    u8 pad_0[24];
    float f_18;
} __attribute__((packed, aligned(4)));
struct R8uV001956b8_1 {
    u8 pad_0[292];
    u32 f_124;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00195898_0 R8uV00195898_0;
struct R8uV00195898_0 {
    u8 pad_0[312];
    s32 f_138;
} __attribute__((packed, aligned(4)));
typedef struct R8uV001959cc_0 R8uV001959cc_0;
typedef struct R8uV001959cc_1 R8uV001959cc_1;
struct R8uV001959cc_0 {
    u8 pad_0[4];
    s32 f_4;
} __attribute__((packed, aligned(4)));
struct R8uV001959cc_1 {
    u8 pad_0[312];
    GT_PTR32(R8uV001959cc_0) f_138;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00195cb4_0 R8uV00195cb4_0;
typedef struct R8uV00195cb4_1 R8uV00195cb4_1;
struct R8uV00195cb4_0 {
    u8 pad_0[244];
    s32 f_f4;
    u8 pad_f8[44];
    s32 f_124;
    u32 f_128;
    s32 f_12c;
    s32 f_130;
    s32 f_134;
} __attribute__((packed, aligned(4)));
struct R8uV00195cb4_1 {
    s32 f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00196440_0 R8uV00196440_0;
struct R8uV00196440_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
    u8 pad_3c[252];
    u32 f_138;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00196490_0 R8uV00196490_0;
struct R8uV00196490_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
    u8 pad_3c[252];
    u32 f_138;
} __attribute__((packed, aligned(4)));
typedef struct R8uV001964e0_0 R8uV001964e0_0;
struct R8uV001964e0_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
    u8 pad_3c[252];
    u32 f_138;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00196794_0 R8uV00196794_0;
struct R8uV00196794_0 {
    u8 pad_0[20];
    s32 f_14;
} __attribute__((packed, aligned(4)));
typedef struct R8uV001969e4_0 R8uV001969e4_0;
typedef struct R8uV001969e4_1 R8uV001969e4_1;
struct R8uV001969e4_0 {
    u8 pad_0[288];
    s16 f_120;
    s16 f_122;
    s16 f_124;
    s16 f_126;
} __attribute__((packed, aligned(4)));
struct R8uV001969e4_1 {
    s32 f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00196c9c_0 R8uV00196c9c_0;
struct R8uV00196c9c_0 {
    u8 pad_0[228];
    u32 f_e4;
    u8 pad_e8[56];
    s16 f_120;
    s16 f_122;
    s16 f_124;
    s16 f_126;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00197180_0 R8uV00197180_0;
struct R8uV00197180_0 {
    u8 pad_0[20];
    s32 f_14;
} __attribute__((packed, aligned(4)));
typedef struct R8uV001984f4_0 R8uV001984f4_0;
struct R8uV001984f4_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[28];
    u32 f_20;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00198a9c_0 R8uV00198a9c_0;
struct R8uV00198a9c_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[28];
    u32 f_20;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00198af0_0 R8uV00198af0_0;
struct R8uV00198af0_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[28];
    u32 f_20;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00199108_0 R8uV00199108_0;
struct R8uV00199108_0 {
    u8 pad_0[292];
    float f_124;
    float f_128;
    u8 pad_12c[16];
    u32 f_13c;
    u8 pad_140[12];
    float f_14c;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00199174_0 R8uV00199174_0;
struct R8uV00199174_0 {
    u8 pad_0[288];
    float f_120;
    float f_124;
    float f_128;
    u8 pad_12c[8];
    float f_134;
    u8 pad_138[4];
    u32 f_13c;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00199214_0 R8uV00199214_0;
struct R8uV00199214_0 {
    u8 pad_0[288];
    float f_120;
    float f_124;
    float f_128;
    u8 pad_12c[8];
    float f_134;
    u8 pad_138[4];
    u32 f_13c;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0019938c_0 R8uV0019938c_0;
struct R8uV0019938c_0 {
    u8 pad_0[288];
    float f_120;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00199540_0 R8uV00199540_0;
typedef struct R8uV00199540_1 R8uV00199540_1;
struct R8uV00199540_0 {
    u8 pad_0[288];
    float f_120;
} __attribute__((packed, aligned(4)));
struct R8uV00199540_1 {
    u8 pad_0[40];
    u32 f_28;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00199f68_0 R8uV00199f68_0;
struct R8uV00199f68_0 {
    s32 f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0019a1a8_0 R8uV0019a1a8_0;
struct R8uV0019a1a8_0 {
    u8 pad_0[20];
    s32 f_14;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0019a24c_0 R8uV0019a24c_0;
struct R8uV0019a24c_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0019a2a8_0 R8uV0019a2a8_0;
struct R8uV0019a2a8_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0019a304_0 R8uV0019a304_0;
struct R8uV0019a304_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0019b764_0 R8uV0019b764_0;
typedef struct R8uV0019b764_1 R8uV0019b764_1;
struct R8uV0019b764_0 {
    u8 pad_0[20];
    GT_PTR32(void) f_14;
} __attribute__((packed, aligned(4)));
struct R8uV0019b764_1 {
    u8 pad_0[360];
    s32 f_168;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0019b82c_0 R8uV0019b82c_0;
typedef struct R8uV0019b82c_1 R8uV0019b82c_1;
struct R8uV0019b82c_0 {
    u8 pad_0[20];
    GT_PTR32(void) f_14;
} __attribute__((packed, aligned(4)));
struct R8uV0019b82c_1 {
    u8 pad_0[364];
    s32 f_16c;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0019bed4_0 R8uV0019bed4_0;
typedef struct R8uV0019bed4_1 R8uV0019bed4_1;
struct R8uV0019bed4_0 {
    u8 pad_0[288];
    float f_120;
    u8 pad_124[16];
    float f_134;
    float f_138;
    u32 f_13c;
    u8 pad_140[20];
    s32 f_154;
} __attribute__((packed, aligned(4)));
struct R8uV0019bed4_1 {
    u8 pad_0[40];
    s32 f_28;
    u8 pad_2c[16];
    s8 f_3c;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0019cd88_0 R8uV0019cd88_0;
struct R8uV0019cd88_0 {
    u8 pad_0[168];
    s32 f_a8;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0019d214_0 R8uV0019d214_0;
struct R8uV0019d214_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
    u8 pad_3c[108];
    u32 f_a8;
    u32 f_ac;
    u32 f_b0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0019d298_0 R8uV0019d298_0;
struct R8uV0019d298_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
    u8 pad_3c[108];
    u32 f_a8;
    u32 f_ac;
    u32 f_b0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0019d584_0 R8uV0019d584_0;
struct R8uV0019d584_0 {
    u8 pad_0[20];
    s32 f_14;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0019d628_0 R8uV0019d628_0;
struct R8uV0019d628_0 {
    u8 pad_0[20];
    s32 f_14;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0019efcc_0 R8uV0019efcc_0;
struct R8uV0019efcc_0 {
    u8 pad_0[8];
    u32 f_8;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0019f0d4_0 R8uV0019f0d4_0;
struct R8uV0019f0d4_0 {
    u8 pad_0[336];
    s32 f_150;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0019f130_0 R8uV0019f130_0;
typedef struct R8uV0019f130_1 R8uV0019f130_1;
struct R8uV0019f130_0 {
    u8 pad_0[4];
    s32 f_4;
} __attribute__((packed, aligned(4)));
struct R8uV0019f130_1 {
    u8 pad_0[324];
    GT_PTR32(R8uV0019f130_0) f_144;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0019f2c4_0 R8uV0019f2c4_0;
typedef struct R8uV0019f2c4_1 R8uV0019f2c4_1;
struct R8uV0019f2c4_0 {
    u8 pad_0[336];
    s32 f_150;
} __attribute__((packed, aligned(4)));
struct R8uV0019f2c4_1 {
    u32 f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0019f348_0 R8uV0019f348_0;
typedef struct R8uV0019f348_1 R8uV0019f348_1;
typedef struct R8uV0019f348_2 R8uV0019f348_2;
struct R8uV0019f348_0 {
    u8 pad_0[336];
    s32 f_150;
} __attribute__((packed, aligned(4)));
struct R8uV0019f348_1 {
    u32 f_0;
} __attribute__((packed, aligned(4)));
struct R8uV0019f348_2 {
    u8 f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0019f3f0_0 R8uV0019f3f0_0;
typedef struct R8uV0019f3f0_1 R8uV0019f3f0_1;
struct R8uV0019f3f0_0 {
    u8 pad_0[336];
    s32 f_150;
} __attribute__((packed, aligned(4)));
struct R8uV0019f3f0_1 {
    u32 f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV001a00f4_0 R8uV001a00f4_0;
struct R8uV001a00f4_0 {
    u8 pad_0[300];
    u32 f_12c;
} __attribute__((packed, aligned(4)));
typedef struct R8uV001a0c18_0 R8uV001a0c18_0;
struct R8uV001a0c18_0 {
    u8 pad_0[20];
    s32 f_14;
} __attribute__((packed, aligned(4)));
typedef struct R8uV001a0db8_0 R8uV001a0db8_0;
struct R8uV001a0db8_0 {
    u8 pad_0[336];
    s32 f_150;
} __attribute__((packed, aligned(4)));
typedef struct R8uV001a1314_0 R8uV001a1314_0;
struct R8uV001a1314_0 {
    u8 pad_0[348];
    u32 f_15c;
    GT_PTR32(void) f_160;
    GT_PTR32(void) f_164;
    u32 f_168;
} __attribute__((packed, aligned(4)));
typedef struct R8uV001a16e0_0 R8uV001a16e0_0;
struct R8uV001a16e0_0 {
    u8 pad_0[372];
    u32 f_174;
    GT_PTR32(void) f_178;
    GT_PTR32(void) f_17c;
    u32 f_180;
} __attribute__((packed, aligned(4)));
typedef struct R8uV001a2a34_0 R8uV001a2a34_0;
struct R8uV001a2a34_0 {
    u32 f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV001a2c20_0 R8uV001a2c20_0;
typedef struct R8uV001a2c20_1 R8uV001a2c20_1;
struct R8uV001a2c20_0 {
    u8 pad_0[20];
    GT_PTR32(R8uV001a2c20_1) f_14;
} __attribute__((packed, aligned(4)));
struct R8uV001a2c20_1 {
    u8 pad_0[308];
    u32 f_134;
} __attribute__((packed, aligned(4)));
typedef struct R8uV001a2ea4_0 R8uV001a2ea4_0;
struct R8uV001a2ea4_0 {
    u8 pad_0[24];
    u32 f_18;
} __attribute__((packed, aligned(4)));
typedef struct R8uV001a2ef0_0 R8uV001a2ef0_0;
struct R8uV001a2ef0_0 {
    u8 pad_0[24];
    u32 f_18;
} __attribute__((packed, aligned(4)));
typedef struct R8uV001a2f38_0 R8uV001a2f38_0;
struct R8uV001a2f38_0 {
    u8 pad_0[28];
    u32 f_1c;
} __attribute__((packed, aligned(4)));
typedef struct R8uV001a2f84_0 R8uV001a2f84_0;
struct R8uV001a2f84_0 {
    u8 pad_0[28];
    u32 f_1c;
} __attribute__((packed, aligned(4)));
typedef struct R8uV001a30d4_0 R8uV001a30d4_0;
struct R8uV001a30d4_0 {
    u8 pad_0[20];
    u32 f_14;
} __attribute__((packed, aligned(4)));
typedef struct R8uV001a317c_0 R8uV001a317c_0;
struct R8uV001a317c_0 {
    u8 pad_0[20];
    u32 f_14;
} __attribute__((packed, aligned(4)));
typedef struct R8uV001a4864_0 R8uV001a4864_0;
struct R8uV001a4864_0 {
    u32 f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV001a4880_0 R8uV001a4880_0;
struct R8uV001a4880_0 {
    u32 f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV001a489c_0 R8uV001a489c_0;
struct R8uV001a489c_0 {
    u32 f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV001a4dfc_0 R8uV001a4dfc_0;
struct R8uV001a4dfc_0 {
    u8 pad_0[264];
    u32 f_108;
    u32 f_10c;
} __attribute__((packed, aligned(4)));
typedef struct R8uV001a5570_1 R8uV001a5570_1;
struct R8uV001a5570_1 {
    u8 pad_0[376];
    GT_PTR32(void) f_178;
    GT_PTR32(void) f_17c;
} __attribute__((packed, aligned(4)));
typedef struct R8uV001a66b0_0 R8uV001a66b0_0;
typedef struct R8uV001a66b0_1 R8uV001a66b0_1;
struct R8uV001a66b0_0 {
    u8 pad_0[48];
    GT_PTR32(R8uV001a66b0_1) f_30;
    GT_PTR32(void) f_34;
} __attribute__((packed, aligned(4)));
struct R8uV001a66b0_1 {
    u32 f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV001a6910_0 R8uV001a6910_0;
struct R8uV001a6910_0 {
    u8 pad_0[252];
    u8 f_fc;
} __attribute__((packed, aligned(4)));
typedef struct R8uV001a695c_0 R8uV001a695c_0;
typedef struct R8uV001a695c_1 R8uV001a695c_1;
struct R8uV001a695c_0 {
    u8 pad_0[228];
    u32 f_e4;
    u32 f_e8;
} __attribute__((packed, aligned(4)));
struct R8uV001a695c_1 {
    u32 f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV001a69bc_0 R8uV001a69bc_0;
struct R8uV001a69bc_0 {
    u8 pad_0[116];
    u32 f_74;
    u32 f_78;
    u32 f_7c;
    u32 f_80;
    u32 f_84;
    u32 f_88;
    u8 pad_8c[88];
    u32 f_e4;
    u32 f_e8;
    u8 pad_ec[12];
    s8 f_f8;
    s8 f_f9;
    u8 f_fa;
} __attribute__((packed, aligned(4)));
typedef struct R8uV001a6a94_0 R8uV001a6a94_0;
struct R8uV001a6a94_0 {
    u8 pad_0[116];
    u32 f_74;
    u32 f_78;
    u32 f_7c;
    u32 f_80;
    u32 f_84;
    u32 f_88;
    u8 pad_8c[88];
    u32 f_e4;
    u32 f_e8;
    u8 pad_ec[12];
    s8 f_f8;
    s8 f_f9;
    u8 f_fa;
} __attribute__((packed, aligned(4)));
typedef struct R8uV001a6d34_0 R8uV001a6d34_0;
typedef struct R8uV001a6d34_1 R8uV001a6d34_1;
struct R8uV001a6d34_0 {
    u8 pad_0[200];
    float f_c8;
    float f_cc;
    float f_d0;
    float f_d4;
    float f_d8;
    float f_dc;
    float f_e0;
    float f_e4;
    float f_e8;
    float f_ec; /* copy of f_e0 (lwc1/swc1) */
    u8 pad_f0[8];
    s8 f_f8;
    s8 f_f9;
    u8 f_fa;
} __attribute__((packed, aligned(4)));
struct R8uV001a6d34_1 {
    u8 pad_0[212];
    float f_d4;
    float f_d8;
    float f_dc;
    u32 f_e0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV001a70c8_0 R8uV001a70c8_0;
struct R8uV001a70c8_0 {
    u8 pad_0[196];
    u32 f_c4;
} __attribute__((packed, aligned(4)));
typedef struct R8uV001a7114_0 R8uV001a7114_0;
typedef struct R8uV001a7114_1 R8uV001a7114_1;
struct R8uV001a7114_0 {
    u8 pad_0[224];
    u32 f_e0;
} __attribute__((packed, aligned(4)));
struct R8uV001a7114_1 {
    u8 pad_0[196];
    GT_PTR32(R8uV001a7114_0) f_c4;
} __attribute__((packed, aligned(4)));
typedef struct R8uV001a7194_0 R8uV001a7194_0;
struct R8uV001a7194_0 {
    s32 f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV001a7274_0 R8uV001a7274_0;
struct R8uV001a7274_0 {
    u8 pad_0[104];
    s32 f_68;
} __attribute__((packed, aligned(4)));
typedef struct R8uV001a7b0c_0 R8uV001a7b0c_0;
struct R8uV001a7b0c_0 {
    u8 pad_0[184];
    s32 f_b8;
} __attribute__((packed, aligned(4)));
typedef struct R8uV001a8bb4_0 R8uV001a8bb4_0;
struct R8uV001a8bb4_0 {
    u8 pad_0[192];
    s32 f_c0;
    u8 pad_c4[44];
    s32 f_f0;
    s32 f_f4;
    u8 pad_f8[4];
    s8 f_fc;
} __attribute__((packed, aligned(4)));
typedef struct R8uV001a96fc_0 R8uV001a96fc_0;
typedef struct R8uV001a96fc_1 R8uV001a96fc_1;
struct R8uV001a96fc_0 {
    u8 pad_0[304];
    GT_PTR32(R8uV001a96fc_1) f_130;
    GT_PTR32(void) f_134;
} __attribute__((packed, aligned(4)));
struct R8uV001a96fc_1 {
    u32 f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV001ab5e8_0 R8uV001ab5e8_0;
struct R8uV001ab5e8_0 {
    u8 pad_0[252];
    s8 f_fc;
    u8 f_fd;
} __attribute__((packed, aligned(4)));
typedef struct R8uV001ab6a0_0 R8uV001ab6a0_0;
typedef struct R8uV001ab6a0_1 R8uV001ab6a0_1;
struct R8uV001ab6a0_0 {
    u8 pad_0[244];
    u32 f_f4;
} __attribute__((packed, aligned(4)));
struct R8uV001ab6a0_1 {
    u8 pad_0[184];
    s32 f_b8;
    GT_PTR32(void) f_bc;
    s32 f_c0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV001ab91c_0 R8uV001ab91c_0;
struct R8uV001ab91c_0 {
    u8 pad_0[48];
    s32 f_30;
    s32 f_34;
} __attribute__((packed, aligned(4)));

void r8u_fn_001850c8(s32 value, s32 value2);
void r8u_fn_00185258(void);
u32 r8u_fn_0018544c(u32 value, R8uV0018544c_0 * value2);
void r8u_fn_0018549c(R8uV0018549c_0 * value, u32 value2);
void r8u_fn_001854e4(R8uV001854e4_0 * value, u32 value2);
void r8u_fn_0018552c(R8uV0018552c_0 * value, u32 value2);
u32 r8u_fn_001860cc(R8uV001860cc_0 * value, u32 value2);
void *r8u_fn_00186a8c(u32 value);
u32 r8u_fn_0018952c(u32 * self);
u32 r8u_fn_001895a0(R8uV001895a0_0 * self);
u32 r8u_fn_001896d8(R8uV001896d8_0 * self);
u32 r8u_fn_00189854(R8uV00189854_0 * value, s32 value2);
u32 r8u_fn_00189910(R8uV00189910_0 * value, u32 value2, R8uV00189910_1 * value3);
void r8u_fn_00189abc(s32 value, s32 value2);
void r8u_fn_00189b4c(void);
void *r8u_fn_0018bf88(u32 value);
void r8u_fn_0018c00c(R8uV0018c00c_1 * value);
u32 r8u_fn_0018d0cc(u32 * self);
void * r8u_fn_0018d490(R8uV0018d490_0 * self);
void r8u_fn_0018d6e8(s32 value, s32 value2);
void r8u_fn_0018d738(void);
void r8u_fn_0018dbd8(s32 value, s32 value2);
void r8u_fn_0018dc28(void);
void r8u_fn_0018e68c(s32 value, s32 value2);
void r8u_fn_0018e6dc(void);
void r8u_fn_0018e8a0(R8uV0018e8a0_0 * value, s32 value2);
u32 r8u_fn_0018f0f8(R8uV0018f0f8_0 * self);
u32 r8u_fn_0018f15c(R8uV0018f15c_0 * self);
void r8u_fn_0018f1c0(R8uV0018f1c0_0 * self);
void r8u_fn_0018f304(s32 value, s32 value2);
void r8u_fn_0018f468(void);
void r8u_fn_0018f474(void);
void r8u_fn_0018f480(R8uV0018f480_0 * value, s32 value2);
void * r8u_fn_0018f668(R8uV0018f668_1 * value);
void r8u_fn_0018f9d4(R8uV0018f9d4_0 * value, s32 value2);
u32 r8u_fn_0018fecc(R8uV0018fecc_0 * self);
u32 r8u_fn_0018ff1c(R8uV0018ff1c_0 * self);
void r8u_fn_0018ff6c(R8uV0018ff6c_0 * self);
void *r8u_fn_001901f0(u32 value);
void r8u_fn_001904cc(s32 value, s32 value2);
void r8u_fn_0019055c(void);
void r8u_fn_00190568(void);
void r8u_fn_00190574(void * value, u32 value2);
void r8u_fn_00190c00(void * value, u32 value2);
u32 r8u_fn_00190d78(R8uV00190d78_0 * self);
u32 r8u_fn_00190dc4(R8uV00190dc4_0 * self);
void r8u_fn_00190e10(R8uV00190e10_0 * self);
void r8u_fn_00191188(s32 value, s32 value2);
void r8u_fn_001912b0(void);
void *r8u_fn_001919d4(u32 value);
u32 r8u_fn_00191cb8(float value, R8uV00191cb8_0 * value2);
u32 r8u_fn_00191d30(float value, R8uV00191d30_0 * value2);
void r8u_fn_00191edc(void);
void r8u_fn_00191f54(s32 value, s32 value2);
void r8u_fn_0019219c(void);
void r8u_fn_001921a8(void);
void r8u_fn_00192200(R8uV00192200_0 * value, u32 value2);
u32 r8u_fn_00192250(u32 value, R8uV00192250_0 * value2);
u32 r8u_fn_001922b8(R8uV001922b8_0 * value, R8uV001922b8_1 * other);
float r8u_fn_00192308(R8uV00192308_0 * value);
u32 r8u_fn_00192354(float value, R8uV00192354_0 * value2);
u32 r8u_fn_0019239c(R8uV0019239c_0 * value);
u32 r8u_fn_001923ec(u32 value);
void r8u_fn_001925f0(R8uV001925f0_0 * value);
void r8u_fn_001929bc(R8uV001929bc_0 * value, s32 value2);
void * r8u_fn_00192a18(float value, R8uV00192a18_0 * other, R8uV00192a18_1 * third);
void *r8u_fn_001938c8(u32 value);
float r8u_fn_001956b8(R8uV001956b8_1 * value);
void r8u_fn_00195784(s32 value, s32 value2);
void r8u_fn_00195880(void);
void r8u_fn_0019588c(void);
void r8u_fn_00195898(R8uV00195898_0 * value, s32 value2);
void * r8u_fn_001959cc(R8uV001959cc_1 * value);
void r8u_fn_00195cb4(R8uV00195cb4_0 * value, s32 value2);
u32 r8u_fn_00196440(R8uV00196440_0 * self);
u32 r8u_fn_00196490(R8uV00196490_0 * self);
void r8u_fn_001964e0(R8uV001964e0_0 * self);
void *r8u_fn_00196794(u32 value);
void r8u_fn_001969e4(R8uV001969e4_0 * value, R8uV001969e4_1 * other, R8uV001969e4_1 * third, R8uV001969e4_1 * fourth, R8uV001969e4_1 * arg_ptr_4);
void r8u_fn_00196ad0(s32 value, s32 value2);
void r8u_fn_00196c90(void);
void r8u_fn_00196c9c(R8uV00196c9c_0 * value, s32 value2, s32 value3, s32 value4, s32 value5);
void *r8u_fn_00197180(u32 value);
void r8u_fn_001978f0(s32 value, s32 value2);
void r8u_fn_00197940(void);
void r8u_fn_00198254(s32 value, s32 value2);
void r8u_fn_001982a4(void);
void r8u_fn_001984f4(R8uV001984f4_0 * self);
void r8u_fn_00198764(u32 value, u32 value2, u32 value3, u32 value4, u32 value5);
void r8u_fn_001987f4(u32 value, u32 value2, u32 value3, u32 value4, u32 value5);
void r8u_fn_0019897c(u32 value, u32 value2, u32 value3, u32 value4, u32 value5);
void r8u_fn_00198a0c(u32 value, u32 value2, u32 value3, u32 value4, u32 value5);
u32 r8u_fn_00198a9c(R8uV00198a9c_0 * self);
u32 r8u_fn_00198af0(R8uV00198af0_0 * self);
void r8u_fn_00198d50(u32 * self);
void r8u_fn_00199108(float value, R8uV00199108_0 * value2);
u32 r8u_fn_00199174(float value, R8uV00199174_0 * value2);
u32 r8u_fn_00199214(float value, R8uV00199214_0 * value2);
u32 r8u_fn_0019938c(R8uV0019938c_0 * value, u32 value2, void *object3);
u32 r8u_fn_00199540(R8uV00199540_0 * value, u32 value2, R8uV00199540_1 * value3);
void r8u_fn_00199690(s32 value, s32 value2);
void r8u_fn_001998b8(void);
u32 r8u_fn_00199f68(u32 value, R8uV00199f68_0 * other);
void *r8u_fn_0019a1a8(u32 value);
u32 r8u_fn_0019a24c(R8uV0019a24c_0 * self);
u32 r8u_fn_0019a2a8(R8uV0019a2a8_0 * self);
void r8u_fn_0019a304(R8uV0019a304_0 * self);
void r8u_fn_0019b764(R8uV0019b764_1 * value, u32 value2);
void r8u_fn_0019b82c(R8uV0019b82c_1 * value, u32 value2);
u32 r8u_fn_0019bed4(R8uV0019bed4_0 * value, u32 value2, R8uV0019bed4_1 * value3);
void r8u_fn_0019cd88(R8uV0019cd88_0 * value, s32 value2);
u32 r8u_fn_0019d214(R8uV0019d214_0 * self);
u32 r8u_fn_0019d298(R8uV0019d298_0 * self);
void *r8u_fn_0019d584(u32 value);
void *r8u_fn_0019d628(u32 value);
void r8u_fn_0019e650(s32 value, s32 value2);
void r8u_fn_0019e6a0(void);
void r8u_fn_0019eb94(void);
void r8u_fn_0019eb9c(void);
void r8u_fn_0019eba4(void);
void r8u_fn_0019ebe8(void *object1, u32 value2);
void r8u_fn_0019ec00(s32 value, s32 value2);
void r8u_fn_0019efb4(void);
void r8u_fn_0019efc0(void);
void r8u_fn_0019efcc(s32 value, u32 value2);
void r8u_fn_0019f0d4(R8uV0019f0d4_0 * value);
void * r8u_fn_0019f130(R8uV0019f130_1 * value);
u32 r8u_fn_0019f2c4(R8uV0019f2c4_0 * value, R8uV0019f2c4_1 * other);
s32 r8u_fn_0019f348(R8uV0019f348_0 * value, R8uV0019f348_1 * other, R8uV0019f348_2 * third, R8uV0019f348_1 * fourth);
u32 r8u_fn_0019f3f0(R8uV0019f3f0_0 * value, R8uV0019f3f0_1 * other);
u32 r8u_fn_001a00f4(R8uV001a00f4_0 * value, u32 value2);
void *r8u_fn_001a0c18(u32 value);
void r8u_fn_001a0db8(R8uV001a0db8_0 * value);
void r8u_fn_001a1314(R8uV001a1314_0 * value);
void r8u_fn_001a16e0(R8uV001a16e0_0 * value);
void r8u_fn_001a2964(void);
s32 r8u_fn_001a296c(s32 value);
s32 r8u_fn_001a2974(s32 value);
s32 r8u_fn_001a297c(s32 value);
s32 r8u_fn_001a2984(s32 value);
void r8u_fn_001a298c(s32 value, s32 value2);
void r8u_fn_001a2a1c(void);
void r8u_fn_001a2a28(void);
void r8u_fn_001a2a34(void * value, R8uV001a2a34_0 * other);
void r8u_fn_001a2c20(R8uV001a2c20_0 * value, u32 value2);
void r8u_fn_001a2e24(u32 value, u32 value2, s32 value3, u32 value4);
u32 r8u_fn_001a2ea4(R8uV001a2ea4_0 * value);
void r8u_fn_001a2ef0(R8uV001a2ef0_0 * value, u32 value2);
u32 r8u_fn_001a2f38(R8uV001a2f38_0 * value);
void r8u_fn_001a2f84(R8uV001a2f84_0 * value, u32 value2);
u32 r8u_fn_001a30d4(R8uV001a30d4_0 * value);
u32 r8u_fn_001a317c(R8uV001a317c_0 * value);
u32 r8u_fn_001a35e4(u32 value, u32 value2);
void r8u_fn_001a3644(u32 value, u32 value2);
void r8u_fn_001a4864(void * value, R8uV001a4864_0 * other);
void r8u_fn_001a4880(void * value, R8uV001a4880_0 * other);
void r8u_fn_001a489c(void * value, R8uV001a489c_0 * other);
u32 r8u_fn_001a490c(u32 value, u32 value2, u32 value3, u32 value4);
void r8u_fn_001a4ca8(void);
void r8u_fn_001a4cb0(void);
void r8u_fn_001a4cb8(void);
void r8u_fn_001a4cc0(void);
void r8u_fn_001a4cc8(void);
void r8u_fn_001a4cd0(void);
void r8u_fn_001a4cd8(void);
void r8u_fn_001a4d04(void);
float r8u_fn_001a4dfc(R8uV001a4dfc_0 * value);
void r8u_fn_001a5004(void);
void r8u_fn_001a51bc(void);
void r8u_fn_001a51c4(void);
void r8u_fn_001a51d4(s32 value, s32 value2);
void r8u_fn_001a52f4(void);
void r8u_fn_001a5300(void);
float r8u_fn_001a54ec(float value, float value2, float value3, float value4);
void r8u_fn_001a5570(R8uV001a5570_1 * value);
u32 r8u_fn_001a6658(u32 value, s32 value2);
u32 r8u_fn_001a66b0(R8uV001a66b0_0 * value);
u32 r8u_fn_001a6910(R8uV001a6910_0 * value);
void r8u_fn_001a695c(R8uV001a695c_0 * value, R8uV001a695c_1 * other, R8uV001a695c_1 * third);
u32 r8u_fn_001a69bc(float value, float value2, R8uV001a69bc_0 * value3);
u32 r8u_fn_001a6a94(float value, float value2, R8uV001a6a94_0 * value3);
void r8u_fn_001a6d34(R8uV001a6d34_0 * value, R8uV001a6d34_1 * value2);
void r8u_fn_001a7008(u32 value, u32 value2);
u32 r8u_fn_001a7068(u32 value);
u32 r8u_fn_001a70c8(R8uV001a70c8_0 * value);
u32 r8u_fn_001a7114(R8uV001a7114_1 * value, R8uV001a7114_0 * value2);
void r8u_fn_001a7194(s32 value, R8uV001a7194_0 * other, R8uV001a7194_0 * third);
u32 r8u_fn_001a7274(R8uV001a7274_0 * value);
u32 r8u_fn_001a7800(u32 value);
u32 r8u_fn_001a7a7c(u32 value, u32 value2, s32 value3, u32 value4);
u32 r8u_fn_001a7b0c(R8uV001a7b0c_0 * value, u32 value2);
void r8u_fn_001a7f68(u32 value);
u32 r8u_fn_001a8bb4(u32 value, R8uV001a8bb4_0 * value2);
void r8u_fn_001a96fc(R8uV001a96fc_0 * value, u32 value2);
u32 r8u_fn_001a9f28(void * self);
u32 r8u_fn_001ab5e8(R8uV001ab5e8_0 * value, u32 value2_word);
void r8u_fn_001ab6a0(R8uV001ab6a0_1 * value);
s32 r8u_fn_001ab91c(R8uV001ab91c_0 * value);
s32 r8u_fn_001ab974(u32 value);
void r8u_fn_001abe00(u32 value, u32 value2, s32 value3, u32 value4);
void r8u_fn_001abf3c(u32 value, u32 value2);

#endif
