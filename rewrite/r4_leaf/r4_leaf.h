/*
 * GT PSP EBOOT (EU UCES01245 v2.00) - Range 4 simple typed leaf functions.
 * Field/word/halfword/byte loads and stores over native pointer arguments; byte helpers
 * come from r4_core.h so no alignment or alias casts are needed on either target.
 *
 * Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md).
 */
#ifndef GT_R4_LEAF_H
#define GT_R4_LEAF_H

#include "../r4_core/r4_core.h"

typedef struct {
    u8 pad[432];
    float value;
} R4LeafFloat432;
_Static_assert(offsetof(R4LeafFloat432, value) == 432, "leaf float 432");
_Static_assert(sizeof(R4LeafFloat432) == 436, "leaf float 432 size");

typedef struct {
    u8 pad[436];
    float value;
} R4LeafFloat436;
_Static_assert(offsetof(R4LeafFloat436, value) == 436, "leaf float 436");
_Static_assert(sizeof(R4LeafFloat436) == 440, "leaf float 436 size");

/* Scalar integer view over a guest object: overlapping widths at one offset.
 * f_<off> is a placeholder field name until the real member is known. */
typedef union R4LeafScalar {
    u8  b;  /* unsigned byte */
    s8  sb; /* signed byte */
    u16 h;  /* unsigned halfword */
    s16 sh; /* signed halfword */
    u32 w;  /* word */
} R4LeafScalar;

typedef struct R4LeafAt20 {
    u8 pad[20];
    R4LeafScalar f_20;
} R4LeafAt20;
_Static_assert(offsetof(R4LeafAt20, f_20) == 20, "leaf scalar at 20");

typedef struct R4LeafAt24 {
    u8 pad[24];
    R4LeafScalar f_24;
} R4LeafAt24;
_Static_assert(offsetof(R4LeafAt24, f_24) == 24, "leaf scalar at 24");

typedef struct R4LeafAt32 {
    u8 pad[32];
    R4LeafScalar f_32;
} R4LeafAt32;
_Static_assert(offsetof(R4LeafAt32, f_32) == 32, "leaf scalar at 32");

typedef struct R4LeafAt40 {
    u8 pad[0x40];
    u32 f_40;
} R4LeafAt40;
_Static_assert(offsetof(R4LeafAt40, f_40) == 0x40, "leaf word at 0x40");

typedef struct R4LeafAt128 {
    u8 pad[128];
    R4LeafScalar f_128;
} R4LeafAt128;
_Static_assert(offsetof(R4LeafAt128, f_128) == 128, "leaf scalar at 128");

/* Odd offset: a 4-byte union would insert alignment padding, so the byte is a plain field. */
typedef struct R4LeafAt505 {
    u8 pad[505];
    u8 f_505;
} R4LeafAt505;
_Static_assert(offsetof(R4LeafAt505, f_505) == 505, "leaf byte at 505");

/* Two selectable float slots with a byte selector just past them (amt911 func_089D83F4). */
typedef struct R4LeafSelect84 {
    u8 pad[0x84];
    float f_84;
    float f_88;
    u8 f_8c;
} R4LeafSelect84;
_Static_assert(offsetof(R4LeafSelect84, f_84) == 0x84, "select float at 0x84");
_Static_assert(offsetof(R4LeafSelect84, f_88) == 0x88, "select float at 0x88");
_Static_assert(offsetof(R4LeafSelect84, f_8c) == 0x8c, "selector byte at 0x8c");

/* Indirect element-address getter: first word is a guest base/pointer, indexed at stride 32. */
typedef struct R4LeafIndirectBase {
    u32 f_00;
} R4LeafIndirectBase;
_Static_assert(offsetof(R4LeafIndirectBase, f_00) == 0, "indirect base at 0");
_Static_assert(sizeof(R4LeafIndirectBase) == 4, "indirect base size");

/* Two adjacent words read as a 64-bit value (lo at +24, hi at +28). */
typedef struct R4LeafPair24 {
    u8 pad[24];
    u32 f_24;
    u32 f_28;
} R4LeafPair24;
_Static_assert(offsetof(R4LeafPair24, f_24) == 24, "leaf pair lo at 24");
_Static_assert(offsetof(R4LeafPair24, f_28) == 28, "leaf pair hi at 28");
_Static_assert(sizeof(R4LeafPair24) == 32, "leaf pair size");


/* Function prototypes. */
u32 r4_leaf_zero_001d1b74(void);
u32 r4_leaf_add_offset_001d698c(u32 self);
u32 r4_leaf_zero_001f12b4(void);
u32 r4_leaf_add_offset_001fc4c8(u32 self);
u32 r4_leaf_add_offset_00202ec0(u32 self);
u32 r4_leaf_add_offset_00202fa8(u32 self);
u32 r4_leaf_add_offset_00202fb0(u32 self);
u32 r4_leaf_add_offset_00202fb8(u32 self);
u32 r4_leaf_zero_00208988(void);
void r4_leaf_empty_0020de08(void);
void r4_leaf_empty_0020de10(void);
void r4_leaf_empty_0020de18(void);
void r4_leaf_empty_0020de20(void);
void r4_leaf_empty_0020de28(void);
u32 r4_leaf_get32_0020e650(void *self);
void r4_leaf_empty_0020eb18(void);
void r4_leaf_empty_0020eb20(void);
void r4_leaf_empty_0020eb40(void);
float r4_leaf_get32_0020eb48(void *self);
float r4_leaf_get32_0020eb50(void *self);
u32 r4_leaf_get8_0020eb58(void *self);
u32 r4_leaf_get32_0020ec40(void *self);
void r4_leaf_empty_0020ec4c(void);
void r4_leaf_empty_0021024c(void);
void r4_leaf_empty_00210254(void);
u32 r4_leaf_get32_002405ec(void *self);
void r4_leaf_empty_002462d4(void);
void r4_leaf_empty_002462dc(void);
void r4_leaf_empty_002462e4(void);
void r4_leaf_empty_0024e6e8(void);
void r4_leaf_empty_0024e718(void);
u32 r4_leaf_zero_0024e748(void);
void r4_leaf_empty_0024e778(void);
void r4_leaf_empty_002521d8(void);
void r4_leaf_empty_00257d0c(void);
void r4_leaf_empty_00257d34(void);
void r4_leaf_empty_0025944c(void);
u32 r4_leaf_get_s8_00259908(void *self);
u32 r4_leaf_get_s16_00259910(void *self);
u32 r4_leaf_get32_00259918(void *self);
u64 r4_leaf_get64_00259920(void *self);
u32 r4_leaf_get8_0025992c(void *self);
u32 r4_leaf_get16_00259934(void *self);
u32 r4_leaf_get32_0025993c(void *self);
u64 r4_leaf_get64_00259944(void *self);
u32 r4_leaf_get_s8_0025b528(void *self);
u32 r4_leaf_get_s16_0025b530(void *self);
u32 r4_leaf_get32_0025b538(void *self);
u32 r4_leaf_get32_0025b540(void *self);
u32 r4_leaf_get8_0025b54c(void *self);
u32 r4_leaf_get16_0025b554(void *self);
u32 r4_leaf_get32_0025b55c(void *self);
u32 r4_leaf_get32_0025b564(void *self);
float r4_leaf_select_float_001d43f4(void *self);
float r4_leaf_select_float_001d4410(void *self);
u32 r4_leaf_indexed_addr_001f5b34(void *self, u32 index);
u32 r4_leaf_indexed_addr_001f5b54(void *self, u32 index);
u32 r4_leaf_dec_field_002115a4(void *self);

#endif
