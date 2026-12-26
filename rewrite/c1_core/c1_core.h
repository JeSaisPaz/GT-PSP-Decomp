#ifndef GT_C1_CORE_H
#define GT_C1_CORE_H
#include "../include/gt_types.h"

typedef struct GtCoreOpaque { u8 bytes[0x10000]; } GtCoreOpaque;
_Static_assert(sizeof(GtCoreOpaque) == 0x10000, "GtCoreOpaque size");

typedef struct GtCoreVtObject { GT_PTR32(const void) vtbl; } GtCoreVtObject;
_Static_assert(offsetof(GtCoreVtObject, vtbl) == 0, "GtCoreVtObject vtbl");
typedef struct GtCoreHolder { GT_PTR32(void) value; } GtCoreHolder;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(GtCoreHolder) == 4, "GtCoreHolder size");
#endif
typedef struct GtCoreRefObject GtCoreRefObject;
typedef void (*GtFn_GtCoreRefVtbl_slot_00)(void);
typedef u32 (*GtFn_GtCoreRefVtbl_slot_04)(GtCoreRefObject *);
typedef void (*GtFn_GtCoreRefVtbl_slot_08)(GtCoreRefObject *);
typedef struct GtCoreRefVtbl {
    GT_FNPTR32(GtFn_GtCoreRefVtbl_slot_00) slot_00;
    GT_FNPTR32(GtFn_GtCoreRefVtbl_slot_04) slot_04;
    GT_FNPTR32(GtFn_GtCoreRefVtbl_slot_08) slot_08;
} GtCoreRefVtbl;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GtCoreRefVtbl, slot_04) == 4, "GtCoreRefVtbl slot_04");
_Static_assert(offsetof(GtCoreRefVtbl, slot_08) == 8, "GtCoreRefVtbl slot_08");
_Static_assert(sizeof(GtCoreRefVtbl) == 0xC, "GtCoreRefVtbl size");
#endif
struct GtCoreRefObject {
    GT_PTR32(const GtCoreRefVtbl) vtbl;
    u32 strong;
    u32 weak;
};
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GtCoreRefObject, vtbl) == 0, "GtCoreRefObject vtbl");
_Static_assert(offsetof(GtCoreRefObject, strong) == 4, "GtCoreRefObject strong");
_Static_assert(offsetof(GtCoreRefObject, weak) == 8, "GtCoreRefObject weak");
_Static_assert(sizeof(GtCoreRefObject) == 0xC, "GtCoreRefObject size");
#endif
typedef struct GtCoreU8_8 { u8 pad_00[8]; u8 value; } GtCoreU8_8;
_Static_assert(offsetof(GtCoreU8_8, value) == 0x8, "GtCoreU8_8 offset");
typedef struct GtCoreU32_14 { u8 pad_00[20]; u32 value; } GtCoreU32_14;
_Static_assert(offsetof(GtCoreU32_14, value) == 0x14, "GtCoreU32_14 offset");
typedef struct GtCoreU32_18 { u8 pad_00[24]; u32 value; } GtCoreU32_18;
_Static_assert(offsetof(GtCoreU32_18, value) == 0x18, "GtCoreU32_18 offset");
typedef struct GtCoreU32_78 { u8 pad_00[120]; u32 value; } GtCoreU32_78;
_Static_assert(offsetof(GtCoreU32_78, value) == 0x78, "GtCoreU32_78 offset");
typedef struct GtCoreU32_4 { u8 pad_00[4]; u32 value; } GtCoreU32_4;
_Static_assert(offsetof(GtCoreU32_4, value) == 0x4, "GtCoreU32_4 offset");
typedef struct GtCorePtr_0 { GT_PTR32(void) value; } GtCorePtr_0;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GtCorePtr_0, value) == 0x0, "GtCorePtr_0 offset");
#endif
typedef struct GtCoreU32_28 { u8 pad_00[40]; u32 value; } GtCoreU32_28;
_Static_assert(offsetof(GtCoreU32_28, value) == 0x28, "GtCoreU32_28 offset");
typedef struct GtCoreU32_0 { u32 value; } GtCoreU32_0;
_Static_assert(offsetof(GtCoreU32_0, value) == 0x0, "GtCoreU32_0 offset");
typedef struct GtCoreU32_5f0 { u8 pad_00[1520]; u32 value; } GtCoreU32_5f0;
_Static_assert(offsetof(GtCoreU32_5f0, value) == 0x5f0, "GtCoreU32_5f0 offset");
typedef struct GtCoreU32_5f4 { u8 pad_00[1524]; u32 value; } GtCoreU32_5f4;
_Static_assert(offsetof(GtCoreU32_5f4, value) == 0x5f4, "GtCoreU32_5f4 offset");
typedef struct GtCoreU32_5ac { u8 pad_00[1452]; u32 value; } GtCoreU32_5ac;
_Static_assert(offsetof(GtCoreU32_5ac, value) == 0x5ac, "GtCoreU32_5ac offset");
typedef struct GtCoreU32_3f98 { u8 pad_00[16280]; u32 value; } GtCoreU32_3f98;
_Static_assert(offsetof(GtCoreU32_3f98, value) == 0x3f98, "GtCoreU32_3f98 offset");
typedef struct GtCoreU32_3f9c { u8 pad_00[16284]; u32 value; } GtCoreU32_3f9c;
_Static_assert(offsetof(GtCoreU32_3f9c, value) == 0x3f9c, "GtCoreU32_3f9c offset");
typedef struct GtCoreF32_3fc0 { u8 pad_00[16320]; float value; } GtCoreF32_3fc0;
_Static_assert(offsetof(GtCoreF32_3fc0, value) == 0x3fc0, "GtCoreF32_3fc0 offset");
typedef struct GtCoreU8_18 { u8 pad_00[24]; u8 value; } GtCoreU8_18;
_Static_assert(offsetof(GtCoreU8_18, value) == 0x18, "GtCoreU8_18 offset");
typedef struct GtCoreU8_19 { u8 pad_00[25]; u8 value; } GtCoreU8_19;
_Static_assert(offsetof(GtCoreU8_19, value) == 0x19, "GtCoreU8_19 offset");
typedef struct GtCoreU8_3fcc { u8 pad_00[16332]; u8 value; } GtCoreU8_3fcc;
_Static_assert(offsetof(GtCoreU8_3fcc, value) == 0x3fcc, "GtCoreU8_3fcc offset");
typedef struct GtCorePtr_4 { u8 pad_00[4]; GT_PTR32(void) value; } GtCorePtr_4;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GtCorePtr_4, value) == 0x4, "GtCorePtr_4 offset");
#endif
typedef struct GtCoreU32_34 { u8 pad_00[52]; u32 value; } GtCoreU32_34;
_Static_assert(offsetof(GtCoreU32_34, value) == 0x34, "GtCoreU32_34 offset");
typedef struct GtCoreU32_44 { u8 pad_00[68]; u32 value; } GtCoreU32_44;
_Static_assert(offsetof(GtCoreU32_44, value) == 0x44, "GtCoreU32_44 offset");
typedef struct GtCoreU32_80 { u8 pad_00[128]; u32 value; } GtCoreU32_80;
_Static_assert(offsetof(GtCoreU32_80, value) == 0x80, "GtCoreU32_80 offset");
typedef struct GtCoreU32_7c { u8 pad_00[124]; u32 value; } GtCoreU32_7c;
_Static_assert(offsetof(GtCoreU32_7c, value) == 0x7c, "GtCoreU32_7c offset");
typedef struct GtCoreU32_6c { u8 pad_00[108]; u32 value; } GtCoreU32_6c;
_Static_assert(offsetof(GtCoreU32_6c, value) == 0x6c, "GtCoreU32_6c offset");
typedef struct GtCoreF32_148 { u8 pad_00[328]; float value; } GtCoreF32_148;
_Static_assert(offsetof(GtCoreF32_148, value) == 0x148, "GtCoreF32_148 offset");
typedef struct GtCoreU32_c { u8 pad_00[12]; u32 value; } GtCoreU32_c;
_Static_assert(offsetof(GtCoreU32_c, value) == 0xc, "GtCoreU32_c offset");
typedef struct GtCoreU32_150 { u8 pad_00[336]; u32 value; } GtCoreU32_150;
_Static_assert(offsetof(GtCoreU32_150, value) == 0x150, "GtCoreU32_150 offset");
typedef struct GtCorePtr_c { u8 pad_00[12]; GT_PTR32(void) value; } GtCorePtr_c;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GtCorePtr_c, value) == 0xc, "GtCorePtr_c offset");
#endif
typedef struct GtCoreF32_30 { u8 pad_00[48]; float value; } GtCoreF32_30;
_Static_assert(offsetof(GtCoreF32_30, value) == 0x30, "GtCoreF32_30 offset");
typedef struct GtCoreF32_34 { u8 pad_00[52]; float value; } GtCoreF32_34;
_Static_assert(offsetof(GtCoreF32_34, value) == 0x34, "GtCoreF32_34 offset");
typedef struct GtCoreF32_38 { u8 pad_00[56]; float value; } GtCoreF32_38;
_Static_assert(offsetof(GtCoreF32_38, value) == 0x38, "GtCoreF32_38 offset");
typedef struct GtCorePtr_5c { u8 pad_00[92]; GT_PTR32(void) value; } GtCorePtr_5c;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GtCorePtr_5c, value) == 0x5c, "GtCorePtr_5c offset");
#endif
typedef struct GtCoreU32_10 { u8 pad_00[16]; u32 value; } GtCoreU32_10;
_Static_assert(offsetof(GtCoreU32_10, value) == 0x10, "GtCoreU32_10 offset");
typedef struct GtCoreU32_8 { u8 pad_00[8]; u32 value; } GtCoreU32_8;
_Static_assert(offsetof(GtCoreU32_8, value) == 0x8, "GtCoreU32_8 offset");
typedef struct GtCoreF32_16e4 { u8 pad_00[5860]; float value; } GtCoreF32_16e4;
_Static_assert(offsetof(GtCoreF32_16e4, value) == 0x16e4, "GtCoreF32_16e4 offset");
typedef struct GtCoreU32_1d0 { u8 pad_00[464]; u32 value; } GtCoreU32_1d0;
_Static_assert(offsetof(GtCoreU32_1d0, value) == 0x1d0, "GtCoreU32_1d0 offset");
typedef struct GtCorePair_0_4 { u32 field_0; u32 field_4; } GtCorePair_0_4;
_Static_assert(offsetof(GtCorePair_0_4, field_0) == 0x0, "GtCorePair_0_4 low");
_Static_assert(offsetof(GtCorePair_0_4, field_4) == 0x4, "GtCorePair_0_4 high");
typedef struct GtCoreU8_6b { u8 pad_00[107]; u8 value; } GtCoreU8_6b;
_Static_assert(offsetof(GtCoreU8_6b, value) == 0x6b, "GtCoreU8_6b offset");
typedef struct GtCoreU32_3c { u8 pad_00[60]; u32 value; } GtCoreU32_3c;
_Static_assert(offsetof(GtCoreU32_3c, value) == 0x3c, "GtCoreU32_3c offset");
typedef struct GtCoreU32_40 { u8 pad_00[64]; u32 value; } GtCoreU32_40;
_Static_assert(offsetof(GtCoreU32_40, value) == 0x40, "GtCoreU32_40 offset");
typedef struct GtCoreU8_2 { u8 pad_00[2]; u8 value; } GtCoreU8_2;
_Static_assert(offsetof(GtCoreU8_2, value) == 0x2, "GtCoreU8_2 offset");
typedef struct GtCorePair_24_28 { u8 pad_0[36]; u32 field_24; u32 field_28; } GtCorePair_24_28;
_Static_assert(offsetof(GtCorePair_24_28, field_24) == 0x24, "GtCorePair_24_28 low");
_Static_assert(offsetof(GtCorePair_24_28, field_28) == 0x28, "GtCorePair_24_28 high");
typedef struct GtCoreU32_310 { u8 pad_00[784]; u32 value; } GtCoreU32_310;
_Static_assert(offsetof(GtCoreU32_310, value) == 0x310, "GtCoreU32_310 offset");
typedef struct GtCoreU32_1e4 { u8 pad_00[484]; u32 value; } GtCoreU32_1e4;
_Static_assert(offsetof(GtCoreU32_1e4, value) == 0x1e4, "GtCoreU32_1e4 offset");
typedef struct GtCorePtr_1e4 { u8 pad_00[484]; GT_PTR32(void) value; } GtCorePtr_1e4;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GtCorePtr_1e4, value) == 0x1e4, "GtCorePtr_1e4 offset");
#endif
typedef struct GtCoreF32_418 { u8 pad_00[1048]; float value; } GtCoreF32_418;
_Static_assert(offsetof(GtCoreF32_418, value) == 0x418, "GtCoreF32_418 offset");
typedef struct GtCoreU32_4d0 { u8 pad_00[1232]; u32 value; } GtCoreU32_4d0;
_Static_assert(offsetof(GtCoreU32_4d0, value) == 0x4d0, "GtCoreU32_4d0 offset");
typedef struct GtCoreU32_4c4 { u8 pad_00[1220]; u32 value; } GtCoreU32_4c4;
_Static_assert(offsetof(GtCoreU32_4c4, value) == 0x4c4, "GtCoreU32_4c4 offset");
typedef struct GtCorePair_18_1c { u8 pad_0[24]; u32 field_18; u32 field_1c; } GtCorePair_18_1c;
_Static_assert(offsetof(GtCorePair_18_1c, field_18) == 0x18, "GtCorePair_18_1c low");
_Static_assert(offsetof(GtCorePair_18_1c, field_1c) == 0x1c, "GtCorePair_18_1c high");
typedef struct GtCoreU32_188 { u8 pad_00[392]; u32 value; } GtCoreU32_188;
_Static_assert(offsetof(GtCoreU32_188, value) == 0x188, "GtCoreU32_188 offset");
typedef struct GtCoreU8_95 { u8 pad_00[149]; u8 value; } GtCoreU8_95;
_Static_assert(offsetof(GtCoreU8_95, value) == 0x95, "GtCoreU8_95 offset");
typedef struct GtCoreU8_94 { u8 pad_00[148]; u8 value; } GtCoreU8_94;
_Static_assert(offsetof(GtCoreU8_94, value) == 0x94, "GtCoreU8_94 offset");
typedef struct GtCoreU32_bc { u8 pad_00[188]; u32 value; } GtCoreU32_bc;
_Static_assert(offsetof(GtCoreU32_bc, value) == 0xbc, "GtCoreU32_bc offset");
typedef struct GtCoreU32_a8 { u8 pad_00[168]; u32 value; } GtCoreU32_a8;
_Static_assert(offsetof(GtCoreU32_a8, value) == 0xa8, "GtCoreU32_a8 offset");
typedef struct GtCoreU32_ac { u8 pad_00[172]; u32 value; } GtCoreU32_ac;
_Static_assert(offsetof(GtCoreU32_ac, value) == 0xac, "GtCoreU32_ac offset");
typedef struct GtCoreU32_a0 { u8 pad_00[160]; u32 value; } GtCoreU32_a0;
_Static_assert(offsetof(GtCoreU32_a0, value) == 0xa0, "GtCoreU32_a0 offset");
typedef struct GtCoreU32_e0 { u8 pad_00[224]; u32 value; } GtCoreU32_e0;
_Static_assert(offsetof(GtCoreU32_e0, value) == 0xe0, "GtCoreU32_e0 offset");
typedef struct GtCoreU32_128 { u8 pad_00[296]; u32 value; } GtCoreU32_128;
_Static_assert(offsetof(GtCoreU32_128, value) == 0x128, "GtCoreU32_128 offset");
typedef struct GtCoreU32_124 { u8 pad_00[292]; u32 value; } GtCoreU32_124;
_Static_assert(offsetof(GtCoreU32_124, value) == 0x124, "GtCoreU32_124 offset");
typedef struct GtCoreU32_12c { u8 pad_00[300]; u32 value; } GtCoreU32_12c;
_Static_assert(offsetof(GtCoreU32_12c, value) == 0x12c, "GtCoreU32_12c offset");
typedef struct GtCoreU8_1e { u8 pad_00[30]; u8 value; } GtCoreU8_1e;
_Static_assert(offsetof(GtCoreU8_1e, value) == 0x1e, "GtCoreU8_1e offset");
typedef struct GtCoreU32_59c { u8 pad_00[1436]; u32 value; } GtCoreU32_59c;
_Static_assert(offsetof(GtCoreU32_59c, value) == 0x59c, "GtCoreU32_59c offset");
typedef struct GtCoreU32_5a4 { u8 pad_00[1444]; u32 value; } GtCoreU32_5a4;
_Static_assert(offsetof(GtCoreU32_5a4, value) == 0x5a4, "GtCoreU32_5a4 offset");
typedef struct GtCoreU32_5a0 { u8 pad_00[1440]; u32 value; } GtCoreU32_5a0;
_Static_assert(offsetof(GtCoreU32_5a0, value) == 0x5a0, "GtCoreU32_5a0 offset");
typedef struct GtCorePair_118_124 { u8 pad_0[280]; u32 field_118; u8 pad_11c[8]; u32 field_124; } GtCorePair_118_124;
_Static_assert(offsetof(GtCorePair_118_124, field_118) == 0x118, "GtCorePair_118_124 low");
_Static_assert(offsetof(GtCorePair_118_124, field_124) == 0x124, "GtCorePair_118_124 high");
typedef struct GtCorePair_11c_128 { u8 pad_0[284]; u32 field_11c; u8 pad_120[8]; u32 field_128; } GtCorePair_11c_128;
_Static_assert(offsetof(GtCorePair_11c_128, field_11c) == 0x11c, "GtCorePair_11c_128 low");
_Static_assert(offsetof(GtCorePair_11c_128, field_128) == 0x128, "GtCorePair_11c_128 high");
typedef struct GtCoreU32_618 { u8 pad_00[1560]; u32 value; } GtCoreU32_618;
_Static_assert(offsetof(GtCoreU32_618, value) == 0x618, "GtCoreU32_618 offset");
typedef struct GtCoreU8_1c { u8 pad_00[28]; u8 value; } GtCoreU8_1c;
_Static_assert(offsetof(GtCoreU8_1c, value) == 0x1c, "GtCoreU8_1c offset");
typedef struct GtCoreU8_44 { u8 pad_00[68]; u8 value; } GtCoreU8_44;
_Static_assert(offsetof(GtCoreU8_44, value) == 0x44, "GtCoreU8_44 offset");
typedef struct GtCoreU32_14c { u8 pad_00[332]; u32 value; } GtCoreU32_14c;
_Static_assert(offsetof(GtCoreU32_14c, value) == 0x14c, "GtCoreU32_14c offset");
typedef struct GtCoreU32_5d4 { u8 pad_00[1492]; u32 value; } GtCoreU32_5d4;
_Static_assert(offsetof(GtCoreU32_5d4, value) == 0x5d4, "GtCoreU32_5d4 offset");
typedef struct GtCoreU32_5d0 { u8 pad_00[1488]; u32 value; } GtCoreU32_5d0;
_Static_assert(offsetof(GtCoreU32_5d0, value) == 0x5d0, "GtCoreU32_5d0 offset");
typedef struct GtCoreU32_5cc { u8 pad_00[1484]; u32 value; } GtCoreU32_5cc;
_Static_assert(offsetof(GtCoreU32_5cc, value) == 0x5cc, "GtCoreU32_5cc offset");
typedef struct GtCoreU32_200 { u8 pad_00[512]; u32 value; } GtCoreU32_200;
_Static_assert(offsetof(GtCoreU32_200, value) == 0x200, "GtCoreU32_200 offset");
typedef struct GtCoreU32_2b8 { u8 pad_00[696]; u32 value; } GtCoreU32_2b8;
_Static_assert(offsetof(GtCoreU32_2b8, value) == 0x2b8, "GtCoreU32_2b8 offset");
typedef struct GtCoreU8_c8 { u8 pad_00[200]; u8 value; } GtCoreU8_c8;
_Static_assert(offsetof(GtCoreU8_c8, value) == 0xc8, "GtCoreU8_c8 offset");
typedef struct GtCoreU8_a { u8 pad_00[10]; u8 value; } GtCoreU8_a;
_Static_assert(offsetof(GtCoreU8_a, value) == 0xa, "GtCoreU8_a offset");
typedef struct GtCoreU8_9 { u8 pad_00[9]; u8 value; } GtCoreU8_9;
_Static_assert(offsetof(GtCoreU8_9, value) == 0x9, "GtCoreU8_9 offset");
typedef struct GtCoreU32_48 { u8 pad_00[72]; u32 value; } GtCoreU32_48;
_Static_assert(offsetof(GtCoreU32_48, value) == 0x48, "GtCoreU32_48 offset");
typedef struct GtCoreU32_2c { u8 pad_00[44]; u32 value; } GtCoreU32_2c;
_Static_assert(offsetof(GtCoreU32_2c, value) == 0x2c, "GtCoreU32_2c offset");
typedef struct GtCoreU8_e4 { u8 pad_00[228]; u8 value; } GtCoreU8_e4;
_Static_assert(offsetof(GtCoreU8_e4, value) == 0xe4, "GtCoreU8_e4 offset");
typedef struct GtCoreU32_5c { u8 pad_00[92]; u32 value; } GtCoreU32_5c;
_Static_assert(offsetof(GtCoreU32_5c, value) == 0x5c, "GtCoreU32_5c offset");
typedef struct GtCoreU8_1a { u8 pad_00[26]; u8 value; } GtCoreU8_1a;
_Static_assert(offsetof(GtCoreU8_1a, value) == 0x1a, "GtCoreU8_1a offset");
typedef struct GtCoreF32_c { u8 pad_00[12]; float value; } GtCoreF32_c;
_Static_assert(offsetof(GtCoreF32_c, value) == 0xc, "GtCoreF32_c offset");
typedef struct GtCoreF32_1c { u8 pad_00[28]; float value; } GtCoreF32_1c;
_Static_assert(offsetof(GtCoreF32_1c, value) == 0x1c, "GtCoreF32_1c offset");
typedef struct GtCoreF32_10 { u8 pad_00[16]; float value; } GtCoreF32_10;
_Static_assert(offsetof(GtCoreF32_10, value) == 0x10, "GtCoreF32_10 offset");
typedef struct GtCoreU32_1e0 { u8 pad_00[480]; u32 value; } GtCoreU32_1e0;
_Static_assert(offsetof(GtCoreU32_1e0, value) == 0x1e0, "GtCoreU32_1e0 offset");
typedef struct GtCoreU32_1fa4 { u8 pad_00[8100]; u32 value; } GtCoreU32_1fa4;
_Static_assert(offsetof(GtCoreU32_1fa4, value) == 0x1fa4, "GtCoreU32_1fa4 offset");
typedef struct GtCoreU32_1fb0 { u8 pad_00[8112]; u32 value; } GtCoreU32_1fb0;
_Static_assert(offsetof(GtCoreU32_1fb0, value) == 0x1fb0, "GtCoreU32_1fb0 offset");
typedef struct GtCoreF32_0 { float value; } GtCoreF32_0;
_Static_assert(offsetof(GtCoreF32_0, value) == 0x0, "GtCoreF32_0 offset");
typedef struct GtCoreF32_4 { u8 pad_00[4]; float value; } GtCoreF32_4;
_Static_assert(offsetof(GtCoreF32_4, value) == 0x4, "GtCoreF32_4 offset");
typedef struct GtCoreU8_4 { u8 pad_00[4]; u8 value; } GtCoreU8_4;
_Static_assert(offsetof(GtCoreU8_4, value) == 0x4, "GtCoreU8_4 offset");
typedef struct GtCorePtr_260 { u8 pad_00[608]; GT_PTR32(void) value; } GtCorePtr_260;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GtCorePtr_260, value) == 0x260, "GtCorePtr_260 offset");
#endif
typedef struct GtCoreU8_0 { u8 value; } GtCoreU8_0;
_Static_assert(offsetof(GtCoreU8_0, value) == 0x0, "GtCoreU8_0 offset");
typedef struct GtCorePtr_8 { u8 pad_00[8]; GT_PTR32(void) value; } GtCorePtr_8;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GtCorePtr_8, value) == 0x8, "GtCorePtr_8 offset");
#endif
typedef struct GtCoreF32_778 { u8 pad_00[1912]; float value; } GtCoreF32_778;
_Static_assert(offsetof(GtCoreF32_778, value) == 0x778, "GtCoreF32_778 offset");
typedef struct GtCoreU8_c { u8 pad_00[12]; u8 value; } GtCoreU8_c;
_Static_assert(offsetof(GtCoreU8_c, value) == 0xc, "GtCoreU8_c offset");
typedef struct GtCoreU32_dc { u8 pad_00[220]; u32 value; } GtCoreU32_dc;
_Static_assert(offsetof(GtCoreU32_dc, value) == 0xdc, "GtCoreU32_dc offset");
typedef struct GtCoreF32_4fc { u8 pad_00[1276]; float value; } GtCoreF32_4fc;
_Static_assert(offsetof(GtCoreF32_4fc, value) == 0x4fc, "GtCoreF32_4fc offset");
typedef struct GtCoreU32_24 { u8 pad_00[36]; u32 value; } GtCoreU32_24;
_Static_assert(offsetof(GtCoreU32_24, value) == 0x24, "GtCoreU32_24 offset");
typedef struct GtCoreU8_14 { u8 pad_00[20]; u8 value; } GtCoreU8_14;
_Static_assert(offsetof(GtCoreU8_14, value) == 0x14, "GtCoreU8_14 offset");
typedef struct GtCoreU32_50 { u8 pad_00[80]; u32 value; } GtCoreU32_50;
_Static_assert(offsetof(GtCoreU32_50, value) == 0x50, "GtCoreU32_50 offset");
typedef struct GtCoreU32_4c { u8 pad_00[76]; u32 value; } GtCoreU32_4c;
_Static_assert(offsetof(GtCoreU32_4c, value) == 0x4c, "GtCoreU32_4c offset");
typedef struct GtCoreF32_c8 { u8 pad_00[200]; float value; } GtCoreF32_c8;
_Static_assert(offsetof(GtCoreF32_c8, value) == 0xc8, "GtCoreF32_c8 offset");
typedef struct GtCoreF32_b8 { u8 pad_00[184]; float value; } GtCoreF32_b8;
_Static_assert(offsetof(GtCoreF32_b8, value) == 0xb8, "GtCoreF32_b8 offset");
typedef struct GtCoreU32_54 { u8 pad_00[84]; u32 value; } GtCoreU32_54;
_Static_assert(offsetof(GtCoreU32_54, value) == 0x54, "GtCoreU32_54 offset");
typedef struct GtCoreU32_180 { u8 pad_00[384]; u32 value; } GtCoreU32_180;
_Static_assert(offsetof(GtCoreU32_180, value) == 0x180, "GtCoreU32_180 offset");
typedef struct GtCoreU8_1ea { u8 pad_00[490]; u8 value; } GtCoreU8_1ea;
_Static_assert(offsetof(GtCoreU8_1ea, value) == 0x1ea, "GtCoreU8_1ea offset");
typedef struct GtCoreF32_20 { u8 pad_00[32]; float value; } GtCoreF32_20;
_Static_assert(offsetof(GtCoreF32_20, value) == 0x20, "GtCoreF32_20 offset");
typedef struct GtCoreF32_120 { u8 pad_00[288]; float value; } GtCoreF32_120;
_Static_assert(offsetof(GtCoreF32_120, value) == 0x120, "GtCoreF32_120 offset");
typedef struct GtCoreF32_124 { u8 pad_00[292]; float value; } GtCoreF32_124;
_Static_assert(offsetof(GtCoreF32_124, value) == 0x124, "GtCoreF32_124 offset");
typedef struct GtCoreF32_14c { u8 pad_00[332]; float value; } GtCoreF32_14c;
_Static_assert(offsetof(GtCoreF32_14c, value) == 0x14c, "GtCoreF32_14c offset");
typedef struct GtCoreF32_128 { u8 pad_00[296]; float value; } GtCoreF32_128;
_Static_assert(offsetof(GtCoreF32_128, value) == 0x128, "GtCoreF32_128 offset");
typedef struct GtCoreF32_134 { u8 pad_00[308]; float value; } GtCoreF32_134;
_Static_assert(offsetof(GtCoreF32_134, value) == 0x134, "GtCoreF32_134 offset");
typedef struct GtCoreU32_64 { u8 pad_00[100]; u32 value; } GtCoreU32_64;
_Static_assert(offsetof(GtCoreU32_64, value) == 0x64, "GtCoreU32_64 offset");
typedef struct GtCoreF32_110 { u8 pad_00[272]; float value; } GtCoreF32_110;
_Static_assert(offsetof(GtCoreF32_110, value) == 0x110, "GtCoreF32_110 offset");
typedef struct GtCoreU8_60 { u8 pad_00[96]; u8 value; } GtCoreU8_60;
_Static_assert(offsetof(GtCoreU8_60, value) == 0x60, "GtCoreU8_60 offset");
typedef struct GtCoreU32_38 { u8 pad_00[56]; u32 value; } GtCoreU32_38;
_Static_assert(offsetof(GtCoreU32_38, value) == 0x38, "GtCoreU32_38 offset");
typedef struct GtCoreU32_198 { u8 pad_00[408]; u32 value; } GtCoreU32_198;
_Static_assert(offsetof(GtCoreU32_198, value) == 0x198, "GtCoreU32_198 offset");
typedef struct GtCoreU32_1c { u8 pad_00[28]; u32 value; } GtCoreU32_1c;
_Static_assert(offsetof(GtCoreU32_1c, value) == 0x1c, "GtCoreU32_1c offset");
typedef struct GtCoreU32_20 { u8 pad_00[32]; u32 value; } GtCoreU32_20;
_Static_assert(offsetof(GtCoreU32_20, value) == 0x20, "GtCoreU32_20 offset");
typedef struct GtCoreU8_24 { u8 pad_00[36]; u8 value; } GtCoreU8_24;
_Static_assert(offsetof(GtCoreU8_24, value) == 0x24, "GtCoreU8_24 offset");
typedef struct GtCoreU8_2c { u8 pad_00[44]; u8 value; } GtCoreU8_2c;
_Static_assert(offsetof(GtCoreU8_2c, value) == 0x2c, "GtCoreU8_2c offset");

#define core_trivial_00000514 FUN_00000514
#define core_thunks_000017a8 FUN_000017a8
#define core_trivial_00001b80 FUN_00001b80
#define core_trivial_00001b88 FUN_00001b88
#define core_trivial_00004518 FUN_00004518
#define core_thunks_00004524 FUN_00004524
#define core_trivial_00005730 FUN_00005730
#define core_trivial_00005738 FUN_00005738
#define core_trivial_00005aec FUN_00005aec
#define core_thunks_00005b28 FUN_00005b28
#define core_factories_00006414 FUN_00006414
#define core_factories_00006464 FUN_00006464
#define core_trivial_000064f4 FUN_000064f4
#define core_thunks_00006530 FUN_00006530
#define core_factories_00006814 FUN_00006814
#define core_factories_00006864 FUN_00006864
#define core_trivial_00006a10 FUN_00006a10
#define core_thunks_00006a4c FUN_00006a4c
#define core_factories_000074ec FUN_000074ec
#define core_factories_0000753c FUN_0000753c
#define core_trivial_000075cc FUN_000075cc
#define core_accessors_00007638 FUN_00007638
#define core_thunks_00007640 FUN_00007640
#define core_factories_00007c78 FUN_00007c78
#define core_trivial_0000962c FUN_0000962c
#define core_thunks_00009668 FUN_00009668
#define core_factories_0000994c FUN_0000994c
#define core_factories_0000999c FUN_0000999c
#define core_trivial_00009b48 FUN_00009b48
#define core_thunks_00009b84 FUN_00009b84
#define core_leaves_00009e40 FUN_00009e40
#define core_factories_0000be04 FUN_0000be04
#define core_factories_0000be54 FUN_0000be54
#define core_trivial_00013918 FUN_00013918
#define core_thunks_00013a4c FUN_00013a4c
#define core_accessors_00013a54 FUN_00013a54
#define core_leaves_00013b08 FUN_00013b08
#define core_accessors_00013dc8 FUN_00013dc8
#define core_trivial_0002062c FUN_0002062c
#define core_thunks_00020668 FUN_00020668
#define core_factories_00020fc0 FUN_00020fc0
#define core_trivial_000252d0 FUN_000252d0
#define core_thunks_0002530c FUN_0002530c
#define core_accessors_000254d0 FUN_000254d0
#define core_thunks_00025680 FUN_00025680
#define core_factories_00029918 FUN_00029918
#define core_factories_000299b8 FUN_000299b8
#define core_trivial_000310a0 FUN_000310a0
#define core_thunks_000310ac FUN_000310ac
#define core_leaves_000310e4 FUN_000310e4
#define core_factories_00031710 FUN_00031710
#define core_factories_00031760 FUN_00031760
#define core_trivial_00031934 FUN_00031934
#define core_thunks_00031940 FUN_00031940
#define core_thunks_00031aa8 FUN_00031aa8
#define core_factories_00031d30 FUN_00031d30
#define core_factories_00031ddc FUN_00031ddc
#define core_trivial_000333f4 FUN_000333f4
#define core_thunks_00033430 FUN_00033430
#define core_constructors_00033468 FUN_00033468
#define core_factories_00033980 FUN_00033980
#define core_factories_00033a2c FUN_00033a2c
#define core_trivial_00034d64 FUN_00034d64
#define core_thunks_00034da0 FUN_00034da0
#define core_forwarders_00034da8 FUN_00034da8
#define core_accessors_00034dc4 FUN_00034dc4
#define core_forwarders_00034e4c FUN_00034e4c
#define core_factories_000362f4 FUN_000362f4
#define core_factories_00036344 FUN_00036344
#define core_trivial_0003d738 FUN_0003d738
#define core_thunks_0003d774 FUN_0003d774
#define core_accessors_0003d77c FUN_0003d77c
#define core_factories_0003f2e0 FUN_0003f2e0
#define core_trivial_0003f3c0 FUN_0003f3c0
#define core_thunks_0003f3fc FUN_0003f3fc
#define core_accessors_0003f404 FUN_0003f404
#define core_factories_000402e8 FUN_000402e8
#define core_factories_00040338 FUN_00040338
#define core_trivial_000405f0 FUN_000405f0
#define core_thunks_0004062c FUN_0004062c
#define core_accessors_00040634 FUN_00040634
#define core_factories_00041444 FUN_00041444
#define core_factories_00041494 FUN_00041494
#define core_trivial_00041754 FUN_00041754
#define core_thunks_00041790 FUN_00041790
#define core_accessors_00041798 FUN_00041798
#define core_factories_000421e4 FUN_000421e4
#define core_factories_00042234 FUN_00042234
#define core_trivial_00042e0c FUN_00042e0c
#define core_thunks_00042e48 FUN_00042e48
#define core_accessors_00042e50 FUN_00042e50
#define core_accessors_00042ec8 FUN_00042ec8
#define core_factories_00044bb0 FUN_00044bb0
#define core_factories_00044e78 FUN_00044e78
#define core_trivial_00048458 FUN_00048458
#define core_thunks_00048494 FUN_00048494
#define core_factories_00048b08 FUN_00048b08
#define core_factories_00048b58 FUN_00048b58
#define core_trivial_00049394 FUN_00049394
#define core_thunks_000493d0 FUN_000493d0
#define core_accessors_000493d8 FUN_000493d8
#define core_accessors_00049448 FUN_00049448
#define core_factories_0004b42c FUN_0004b42c
#define core_factories_0004b47c FUN_0004b47c
#define core_trivial_00050634 FUN_00050634
#define core_thunks_00050670 FUN_00050670
#define core_accessors_00050678 FUN_00050678
#define core_accessors_000506f0 FUN_000506f0
#define core_factories_00050d34 FUN_00050d34
#define core_factories_00051698 FUN_00051698
#define core_trivial_000546b4 FUN_000546b4
#define core_thunks_000546f0 FUN_000546f0
#define core_factories_00054d40 FUN_00054d40
#define core_factories_00054d90 FUN_00054d90
#define core_accessors_00057be8 FUN_00057be8
#define core_accessors_000582b4 FUN_000582b4
#define core_accessors_000582c0 FUN_000582c0
#define core_leaves_00059478 FUN_00059478
#define core_accessors_0005a314 FUN_0005a314
#define core_accessors_0005a414 FUN_0005a414
#define core_accessors_0005a41c FUN_0005a41c
#define core_accessors_0005a710 FUN_0005a710
#define core_accessors_0005adbc FUN_0005adbc
#define core_accessors_0005add4 FUN_0005add4
#define core_accessors_0005adec FUN_0005adec
#define core_accessors_0005adf8 FUN_0005adf8
#define core_accessors_0005ae4c FUN_0005ae4c
#define core_chained_0005afe0 FUN_0005afe0
#define core_chained_0005afec FUN_0005afec
#define core_accessors_0005b07c FUN_0005b07c
#define core_accessors_0005b0b8 FUN_0005b0b8
#define core_accessors_0005c050 FUN_0005c050
#define core_accessors_0005cad0 FUN_0005cad0
#define core_leaves_00061f44 FUN_00061f44
#define core_leaves_00061f60 FUN_00061f60
#define core_trivial_00062398 FUN_00062398
#define core_leaves_000626e8 FUN_000626e8
#define core_trivial_00062908 FUN_00062908
#define core_trivial_00062910 FUN_00062910
#define core_accessors_00062960 FUN_00062960
#define core_leaves_00062970 FUN_00062970
#define core_accessors_000629d4 FUN_000629d4
#define core_trivial_0006523c FUN_0006523c
#define core_accessors_00066280 FUN_00066280
#define core_leaves_00066948 FUN_00066948
#define core_chained_00066f24 FUN_00066f24
#define core_chained_00066f3c FUN_00066f3c
#define core_chained_00066f48 FUN_00066f48
#define core_chained_00066fa8 FUN_00066fa8
#define core_chained_00067074 FUN_00067074
#define core_chained_00067080 FUN_00067080
#define core_chained_00067098 FUN_00067098
#define core_chained_000670ec FUN_000670ec
#define core_leaves_000672c4 FUN_000672c4
#define core_accessors_000672e0 FUN_000672e0
#define core_chained_000672e8 FUN_000672e8
#define core_accessors_0006731c FUN_0006731c
#define core_chained_00067438 FUN_00067438
#define core_thunks_000679a4 FUN_000679a4
#define core_chained_00067aec FUN_00067aec
#define core_accessors_00067d48 FUN_00067d48
#define core_trivial_0006b82c FUN_0006b82c
#define core_accessors_0006b834 FUN_0006b834
#define core_trivial_0006b844 FUN_0006b844
#define core_trivial_0006b84c FUN_0006b84c
#define core_trivial_0006b854 FUN_0006b854
#define core_trivial_0006b86c FUN_0006b86c
#define core_accessors_0006b874 FUN_0006b874
#define core_trivial_0006b884 FUN_0006b884
#define core_trivial_0006b894 FUN_0006b894
#define core_trivial_0006b89c FUN_0006b89c
#define core_trivial_0006b8ac FUN_0006b8ac
#define core_trivial_0006b8b4 FUN_0006b8b4
#define core_trivial_0006b8bc FUN_0006b8bc
#define core_leaves_0006b8c4 FUN_0006b8c4
#define core_trivial_0006b8cc FUN_0006b8cc
#define core_accessors_0006b8d4 FUN_0006b8d4
#define core_accessors_0006b8dc FUN_0006b8dc
#define core_trivial_0006b8e4 FUN_0006b8e4
#define core_accessors_0006c3ac FUN_0006c3ac
#define core_chained_0006c464 FUN_0006c464
#define core_chained_0006c470 FUN_0006c470
#define core_chained_0006c47c FUN_0006c47c
#define core_chained_0006e3dc FUN_0006e3dc
#define core_chained_0006e3e8 FUN_0006e3e8
#define core_chained_0006f8dc FUN_0006f8dc
#define core_accessors_00071088 FUN_00071088
#define core_chained_00071108 FUN_00071108
#define core_leaves_00071524 FUN_00071524
#define core_accessors_00076c3c FUN_00076c3c
#define core_accessors_00076cb0 FUN_00076cb0
#define core_chained_00076cd0 FUN_00076cd0
#define core_accessors_000771ec FUN_000771ec
#define core_forwarders_00077eb0 FUN_00077eb0
#define core_leaves_00077ef4 FUN_00077ef4
#define core_accessors_000785a4 FUN_000785a4
#define core_thunks_00078894 FUN_00078894
#define core_accessors_000788e8 FUN_000788e8
#define core_chained_00078900 FUN_00078900
#define core_trivial_0007890c FUN_0007890c
#define core_trivial_00078914 FUN_00078914
#define core_trivial_00078930 FUN_00078930
#define core_trivial_00078968 FUN_00078968
#define core_trivial_00078998 FUN_00078998
#define core_trivial_000789c8 FUN_000789c8
#define core_trivial_000789f8 FUN_000789f8
#define core_thunks_000794e4 FUN_000794e4
#define core_trivial_0007a260 FUN_0007a260
#define core_accessors_0007a270 FUN_0007a270
#define core_chained_0007dd04 FUN_0007dd04
#define core_trivial_00081280 FUN_00081280
#define core_accessors_000812b4 FUN_000812b4
#define core_accessors_000812bc FUN_000812bc
#define core_accessors_0008198c FUN_0008198c
#define core_thunks_00083f0c FUN_00083f0c
#define core_accessors_0008ab74 FUN_0008ab74
#define core_accessors_0008ab90 FUN_0008ab90
#define core_accessors_0008ab9c FUN_0008ab9c
#define core_accessors_0008abbc FUN_0008abbc
#define core_accessors_0008abc8 FUN_0008abc8
#define core_accessors_0008abd4 FUN_0008abd4
#define core_trivial_0008b3e0 FUN_0008b3e0
#define core_chained_0008b53c FUN_0008b53c
#define core_accessors_0008b548 FUN_0008b548
#define core_accessors_0008b550 FUN_0008b550
#define core_thunks_0008c52c FUN_0008c52c
#define core_leaves_0008d0b8 FUN_0008d0b8
#define core_forwarders_0008d124 FUN_0008d124
#define core_thunks_0008d2cc FUN_0008d2cc
#define core_accessors_0008d5c8 FUN_0008d5c8
#define core_accessors_0008d5e8 FUN_0008d5e8
#define core_accessors_0008d5f0 FUN_0008d5f0
#define core_accessors_0008d600 FUN_0008d600
#define core_accessors_0008d644 FUN_0008d644
#define core_accessors_0008d6c0 FUN_0008d6c0
#define core_accessors_0008e138 FUN_0008e138
#define core_accessors_0008f64c FUN_0008f64c
#define core_trivial_0008f654 FUN_0008f654
#define core_accessors_0008f65c FUN_0008f65c
#define core_accessors_0008f664 FUN_0008f664
#define core_accessors_0008f66c FUN_0008f66c
#define core_accessors_0008f684 FUN_0008f684
#define core_accessors_0008f68c FUN_0008f68c
#define core_accessors_0008f694 FUN_0008f694
#define core_accessors_0008f69c FUN_0008f69c
#define core_accessors_0008f6dc FUN_0008f6dc
#define core_accessors_0008f87c FUN_0008f87c
#define core_accessors_0008fd14 FUN_0008fd14
#define core_accessors_000900e4 FUN_000900e4
#define core_accessors_000900ec FUN_000900ec
#define core_accessors_00090140 FUN_00090140
#define core_accessors_00090170 FUN_00090170
#define core_leaves_00090b60 FUN_00090b60
#define core_leaves_00090b68 FUN_00090b68
#define core_trivial_00092cb8 FUN_00092cb8
#define core_trivial_00092cc0 FUN_00092cc0
#define core_thunks_00092e30 FUN_00092e30
#define core_accessors_00092fb0 FUN_00092fb0
#define core_accessors_00092fb8 FUN_00092fb8
#define core_accessors_000930e0 FUN_000930e0
#define core_leaves_000935c8 FUN_000935c8
#define core_thunks_000944c4 FUN_000944c4
#define core_thunks_000944cc FUN_000944cc
#define core_thunks_000944d4 FUN_000944d4
#define core_leaves_0009467c FUN_0009467c
#define core_leaves_00094684 FUN_00094684
#define core_trivial_00094eb0 FUN_00094eb0
#define core_leaves_000992a0 FUN_000992a0
#define core_chained_0009d408 FUN_0009d408
#define core_leaves_0009ff90 FUN_0009ff90
#define core_forwarders_000a01fc FUN_000a01fc
#define core_accessors_000a029c FUN_000a029c
#define core_accessors_000a02a8 FUN_000a02a8
#define core_leaves_000a1740 FUN_000a1740
#define core_thunks_000a17fc FUN_000a17fc
#define core_accessors_000a1984 FUN_000a1984
#define core_accessors_000a1d0c FUN_000a1d0c
#define core_accessors_000a1e54 FUN_000a1e54
#define core_accessors_000a2ab4 FUN_000a2ab4
#define core_leaves_000a2c68 FUN_000a2c68
#define core_leaves_000a2c70 FUN_000a2c70
#define core_thunks_000a2c78 FUN_000a2c78
#define core_accessors_000a319c FUN_000a319c
#define core_accessors_000a6ae0 FUN_000a6ae0
#define core_accessors_000a7024 FUN_000a7024
#define core_chained_000ab2a4 FUN_000ab2a4
#define core_accessors_000ad330 FUN_000ad330
#define core_leaves_000ad340 FUN_000ad340
#define core_thunks_000ad348 FUN_000ad348
#define core_thunks_000ad3c4 FUN_000ad3c4
#define core_thunks_000ad8a8 FUN_000ad8a8
#define core_trivial_000b0638 FUN_000b0638
#define core_leaves_000b1d30 FUN_000b1d30
#define core_thunks_000b1d94 FUN_000b1d94
#define core_thunks_000b35d0 FUN_000b35d0
#define core_thunks_000b422c FUN_000b422c
#define core_thunks_000b73f0 FUN_000b73f0
#define core_thunks_000bee18 FUN_000bee18
#define core_leaves_000caf48 FUN_000caf48
#define core_leaves_000caf50 FUN_000caf50
#define core_leaves_000caf58 FUN_000caf58
#define core_accessors_000caf60 FUN_000caf60
#define core_accessors_000caf68 FUN_000caf68
#define core_accessors_000caf70 FUN_000caf70
#define core_accessors_000caf78 FUN_000caf78
#define core_accessors_000caf80 FUN_000caf80
#define core_accessors_000cb6d0 FUN_000cb6d0
#define core_accessors_000cba8c FUN_000cba8c
#define core_accessors_000cba94 FUN_000cba94
#define core_thunks_000cc578 FUN_000cc578
#define core_trivial_000cde0c FUN_000cde0c
#define core_trivial_000cde78 FUN_000cde78
#define core_trivial_000cdf60 FUN_000cdf60
#define core_chained_000cea68 FUN_000cea68
#define core_leaves_000cebc0 FUN_000cebc0
#define core_accessors_000cec28 FUN_000cec28
#define core_accessors_000d07d4 FUN_000d07d4
#define core_trivial_000d07dc FUN_000d07dc
#define core_leaves_000d07e4 FUN_000d07e4
#define core_leaves_000d0808 FUN_000d0808
#define core_thunks_000d0e34 FUN_000d0e34
#define core_accessors_000d2910 FUN_000d2910
#define core_leaves_000d299c FUN_000d299c
#define core_leaves_000d3f94 FUN_000d3f94
#define core_accessors_000d5cc4 FUN_000d5cc4
#define core_leaves_000d5e58 FUN_000d5e58
#define core_accessors_000d5f80 FUN_000d5f80
#define core_leaves_000d60b4 FUN_000d60b4
#define core_accessors_000d6160 FUN_000d6160
#define core_accessors_000d6168 FUN_000d6168
#define core_accessors_000d64b0 FUN_000d64b0
#define core_chained_000d6770 FUN_000d6770
#define core_chained_000d677c FUN_000d677c
#define core_accessors_000d67e8 FUN_000d67e8
#define core_leaves_000d6a84 FUN_000d6a84
#define core_leaves_000d6d00 FUN_000d6d00
#define core_leaves_000d6d9c FUN_000d6d9c
#define core_leaves_000d6dac FUN_000d6dac
#define core_leaves_000d6f70 FUN_000d6f70
#define core_leaves_000d6f78 FUN_000d6f78
#define core_leaves_000d6f80 FUN_000d6f80
#define core_accessors_000d6f88 FUN_000d6f88
#define core_accessors_000d75c4 FUN_000d75c4
#define core_leaves_000d75cc FUN_000d75cc
#define core_chained_000e0114 FUN_000e0114
#define core_thunks_000e0160 FUN_000e0160
#define core_accessors_000e08a4 FUN_000e08a4
#define core_accessors_000e09c8 FUN_000e09c8
#define core_accessors_000e09d0 FUN_000e09d0
#define core_accessors_000e09e4 FUN_000e09e4
#define core_forwarders_000e1218 FUN_000e1218
#define core_trivial_000e3688 FUN_000e3688
#define core_trivial_000e3690 FUN_000e3690
#define core_trivial_000e3698 FUN_000e3698
#define core_leaves_000e37a4 FUN_000e37a4
#define core_trivial_000e37ac FUN_000e37ac
#define core_trivial_000e37c0 FUN_000e37c0
#define core_accessors_000e3f14 FUN_000e3f14
#define core_trivial_000e44b0 FUN_000e44b0
#define core_forwarders_000e7168 FUN_000e7168
#define core_accessors_000e8ac8 FUN_000e8ac8
#define core_accessors_000eaeb0 FUN_000eaeb0
#define core_trivial_000eb408 FUN_000eb408
#define core_trivial_000eb418 FUN_000eb418
#define core_trivial_000eb428 FUN_000eb428
#define core_trivial_000eb430 FUN_000eb430
#define core_trivial_000eb438 FUN_000eb438
#define core_thunks_000eb51c FUN_000eb51c
#define core_leaves_000eb910 FUN_000eb910
#define core_leaves_000eced8 FUN_000eced8
#define core_leaves_000ecff8 FUN_000ecff8
#define core_thunks_000ed308 FUN_000ed308
#define core_chained_000f0aa0 FUN_000f0aa0
#define core_destructors_000f2250 FUN_000f2250
#define core_forwarders_000f2284 FUN_000f2284
#define core_trivial_000f4914 FUN_000f4914
#define core_trivial_000f491c FUN_000f491c
#define core_leaves_000f4938 FUN_000f4938
#define core_trivial_000f4940 FUN_000f4940
#define core_thunks_000f9fd8 FUN_000f9fd8
#define core_leaves_000fa2ec FUN_000fa2ec
#define core_accessors_000fa388 FUN_000fa388
#define core_accessors_000fa398 FUN_000fa398
#define core_thunks_000fc0bc FUN_000fc0bc
#define core_thunks_000fc0c4 FUN_000fc0c4
#define core_accessors_001021d0 FUN_001021d0
#define core_trivial_0010233c FUN_0010233c
#define core_accessors_00103d5c FUN_00103d5c
#define core_accessors_00103d64 FUN_00103d64
#define core_accessors_00105998 FUN_00105998
#define core_trivial_00106eac FUN_00106eac
#define core_trivial_00106eb4 FUN_00106eb4
#define core_trivial_00106ebc FUN_00106ebc
#define core_trivial_00106ec4 FUN_00106ec4
#define core_trivial_00106ef0 FUN_00106ef0
#define core_trivial_00106ef8 FUN_00106ef8
#define core_accessors_00106f40 FUN_00106f40
#define core_trivial_00106f48 FUN_00106f48
#define core_trivial_00106f70 FUN_00106f70
#define core_accessors_00106f90 FUN_00106f90
#define core_trivial_0010700c FUN_0010700c
#define core_leaves_001073d0 FUN_001073d0
#define core_leaves_001073d8 FUN_001073d8
#define core_trivial_001074fc FUN_001074fc
#define core_trivial_0010cc6c FUN_0010cc6c
#define core_accessors_0010cc7c FUN_0010cc7c
#define core_accessors_0010d780 FUN_0010d780
#define core_accessors_0010dd80 FUN_0010dd80
#define core_accessors_0011170c FUN_0011170c
#define core_accessors_00113840 FUN_00113840
#define core_leaves_00113890 FUN_00113890
#define core_accessors_00113938 FUN_00113938
#define core_trivial_00113958 FUN_00113958
#define core_trivial_00113960 FUN_00113960
#define core_trivial_00113970 FUN_00113970
#define core_accessors_00113e54 FUN_00113e54
#define core_forwarders_001164c4 FUN_001164c4
#define core_leaves_00116698 FUN_00116698
#define core_leaves_00116864 FUN_00116864
#define core_leaves_00116874 FUN_00116874
#define core_forwarders_00118588 FUN_00118588
#define core_forwarders_001186b0 FUN_001186b0
#define core_leaves_00121b68 FUN_00121b68
#define core_accessors_001220ec FUN_001220ec
#define core_accessors_00123120 FUN_00123120
#define core_accessors_001235a8 FUN_001235a8
#define core_accessors_001237b4 FUN_001237b4
#define core_forwarders_00123bc8 FUN_00123bc8
#define core_thunks_001258c0 FUN_001258c0
#define core_trivial_00125978 FUN_00125978
#define core_leaves_001259c8 FUN_001259c8
#define core_leaves_001259d0 FUN_001259d0
#define core_constructors_00125a08 FUN_00125a08
#define core_forwarders_00125a48 FUN_00125a48
#define core_chained_00125ef8 FUN_00125ef8
#define core_trivial_00125f0c FUN_00125f0c
#define core_thunks_00126978 FUN_00126978
#define core_thunks_00127714 FUN_00127714
#define core_thunks_0012771c FUN_0012771c
#define core_thunks_00127758 FUN_00127758
#define core_leaves_00127768 FUN_00127768
#define core_accessors_001277e0 FUN_001277e0
#define core_chained_00127b10 FUN_00127b10
#define core_thunks_001280b8 FUN_001280b8
#define core_destructors_0012bc8c FUN_0012bc8c
#define core_accessors_0012c2d0 FUN_0012c2d0
#define core_leaves_0012c4c0 FUN_0012c4c0
#define core_leaves_0012c4c8 FUN_0012c4c8
#define core_leaves_0012d68c FUN_0012d68c
#define core_trivial_0012e448 FUN_0012e448
#define core_leaves_0012e798 FUN_0012e798
#define core_thunks_0013200c FUN_0013200c
#define core_trivial_00138804 FUN_00138804
#define core_accessors_0013a0f4 FUN_0013a0f4
#define core_leaves_00142698 FUN_00142698
#define core_accessors_00142708 FUN_00142708
#define core_chained_00143b44 FUN_00143b44
#define core_accessors_00143b98 FUN_00143b98
#define core_thunks_00145aec FUN_00145aec
#define core_thunks_00147f50 FUN_00147f50
#define core_trivial_00148cb8 FUN_00148cb8
#define core_leaves_00149038 FUN_00149038
#define core_accessors_00149048 FUN_00149048
#define core_trivial_0014a714 FUN_0014a714
#define core_accessors_001511b0 FUN_001511b0
#define core_accessors_00151894 FUN_00151894
#define core_accessors_001519c4 FUN_001519c4
#define core_thunks_00154324 FUN_00154324
#define core_accessors_00154d40 FUN_00154d40
#define core_thunks_00154d48 FUN_00154d48
#define core_accessors_0015535c FUN_0015535c
#define core_leaves_0015d474 FUN_0015d474
#define core_chains_001601f4 FUN_001601f4
#define core_thunks_00160224 FUN_00160224
#define core_trivial_00161418 FUN_00161418
#define core_thunks_00161454 FUN_00161454
#define core_thunks_00161854 FUN_00161854
#define core_trivial_00161b18 FUN_00161b18
#define core_thunks_00161b94 FUN_00161b94
#define core_accessors_00161bcc FUN_00161bcc
#define core_accessors_00161be0 FUN_00161be0
#define core_accessors_00161ce0 FUN_00161ce0
#define core_accessors_00161d98 FUN_00161d98
#define core_leaves_00163530 FUN_00163530
#define core_leaves_0016462c FUN_0016462c
#define core_accessors_00164a38 FUN_00164a38
#define core_accessors_00164e68 FUN_00164e68
#define core_thunks_00165178 FUN_00165178
#define core_thunks_00165180 FUN_00165180
#define core_thunks_00165188 FUN_00165188
#define core_thunks_00165190 FUN_00165190
#define core_trivial_0016fb48 FUN_0016fb48
#define core_thunks_0016fb54 FUN_0016fb54
#define core_leaves_0016fb8c FUN_0016fb8c
#define core_thunks_0016fd98 FUN_0016fd98
#define core_thunks_0016fda0 FUN_0016fda0
#define core_thunks_0016fdb0 FUN_0016fdb0
#define core_forwarders_00170124 FUN_00170124
#define core_trivial_001702a4 FUN_001702a4
#define core_thunks_001702b0 FUN_001702b0
#define core_factories_00171b30 FUN_00171b30
#define core_factories_00171b80 FUN_00171b80
#define core_trivial_001727ac FUN_001727ac
#define core_thunks_001727b8 FUN_001727b8
#define core_factories_00172ad4 FUN_00172ad4
#define core_factories_00172b24 FUN_00172b24
#define core_trivial_00172cd0 FUN_00172cd0
#define core_thunks_00172cdc FUN_00172cdc
#define core_factories_00172ff8 FUN_00172ff8
#define core_factories_00173048 FUN_00173048
#define core_trivial_0017321c FUN_0017321c
#define core_thunks_00173258 FUN_00173258
#define core_accessors_00173260 FUN_00173260
#define core_thunks_00173adc FUN_00173adc
#define core_thunks_00173ae4 FUN_00173ae4
#define core_trivial_00179578 FUN_00179578
#define core_thunks_0017966c FUN_0017966c
#define core_trivial_001796c0 FUN_001796c0
#define core_thunks_001796cc FUN_001796cc
#define core_thunks_001799c0 FUN_001799c0
#define core_factories_00179fbc FUN_00179fbc
#define core_factories_0017a00c FUN_0017a00c
#define core_trivial_0017a284 FUN_0017a284
#define core_thunks_0017a290 FUN_0017a290
#define core_leaves_0017a2c8 FUN_0017a2c8
#define core_factories_0017f02c FUN_0017f02c
#define core_factories_0017f07c FUN_0017f07c
#define core_trivial_00184ed8 FUN_00184ed8
#define core_thunks_00184ee4 FUN_00184ee4
#define core_leaves_00184f1c FUN_00184f1c
#define core_leaves_00184f24 FUN_00184f24
#define core_trivial_00189810 FUN_00189810
#define core_thunks_0018981c FUN_0018981c
#define core_trivial_0018d5f0 FUN_0018d5f0
#define core_thunks_0018d5fc FUN_0018d5fc
#define core_trivial_0018dacc FUN_0018dacc
#define core_thunks_0018dad8 FUN_0018dad8
#define core_factories_0018e0e0 FUN_0018e0e0
#define core_factories_0018e130 FUN_0018e130
#define core_trivial_0018e2dc FUN_0018e2dc
#define core_thunks_0018e2e8 FUN_0018e2e8
#define core_factories_0018f018 FUN_0018f018
#define core_factories_0018f068 FUN_0018f068
#define core_trivial_0018f234 FUN_0018f234
#define core_thunks_0018f240 FUN_0018f240
#define core_thunks_0018fbf4 FUN_0018fbf4
#define core_trivial_00190488 FUN_00190488
#define core_thunks_00190494 FUN_00190494
#define core_thunks_001908f4 FUN_001908f4
#define core_factories_00190adc FUN_00190adc
#define core_factories_00190b2c FUN_00190b2c
#define core_trivial_00190f90 FUN_00190f90
#define core_thunks_00190f9c FUN_00190f9c
#define core_thunks_0019137c FUN_0019137c
#define core_trivial_00191c6c FUN_00191c6c
#define core_thunks_00191c78 FUN_00191c78
#define core_leaves_00191cb0 FUN_00191cb0
#define core_leaves_00191da8 FUN_00191da8
#define core_factories_00194758 FUN_00194758
#define core_factories_001947a8 FUN_001947a8
#define core_trivial_00195674 FUN_00195674
#define core_thunks_00195680 FUN_00195680
#define core_factories_00196360 FUN_00196360
#define core_factories_001963b0 FUN_001963b0
#define core_trivial_001968ec FUN_001968ec
#define core_thunks_001968f8 FUN_001968f8
#define core_thunks_00196e08 FUN_00196e08
#define core_trivial_001978ac FUN_001978ac
#define core_thunks_001978b8 FUN_001978b8
#define core_factories_00197c8c FUN_00197c8c
#define core_factories_00197cdc FUN_00197cdc
#define core_trivial_00198210 FUN_00198210
#define core_thunks_0019824c FUN_0019824c
#define core_trivial_00199000 FUN_00199000
#define core_thunks_0019900c FUN_0019900c
#define core_leaves_00199064 FUN_00199064
#define core_leaves_001990a8 FUN_001990a8
#define core_leaves_001990c8 FUN_001990c8
#define core_leaves_00199100 FUN_00199100
#define core_leaves_00199144 FUN_00199144
#define core_leaves_00199164 FUN_00199164
#define core_factories_0019a024 FUN_0019a024
#define core_trivial_0019c6cc FUN_0019c6cc
#define core_thunks_0019c6d8 FUN_0019c6d8
#define core_factories_0019de78 FUN_0019de78
#define core_factories_0019dec8 FUN_0019dec8
#define core_trivial_0019e4e4 FUN_0019e4e4
#define core_thunks_0019e4f0 FUN_0019e4f0
#define core_thunks_0019e74c FUN_0019e74c
#define core_factories_0019e954 FUN_0019e954
#define core_factories_0019e9a4 FUN_0019e9a4
#define core_trivial_0019eb50 FUN_0019eb50
#define core_thunks_0019eb5c FUN_0019eb5c
#define core_thunks_0019f2b4 FUN_0019f2b4
#define core_factories_001a1cf0 FUN_001a1cf0
#define core_factories_001a1d40 FUN_001a1d40
#define core_trivial_001a2920 FUN_001a2920
#define core_thunks_001a292c FUN_001a292c
#define core_thunks_001a2a58 FUN_001a2a58
#define core_thunks_001a2a68 FUN_001a2a68
#define core_trivial_001a48b8 FUN_001a48b8
#define core_thunks_001a48f4 FUN_001a48f4
#define core_accessors_001a48fc FUN_001a48fc
#define core_accessors_001a4988 FUN_001a4988
#define core_leaves_001a4990 FUN_001a4990
#define core_leaves_001a4998 FUN_001a4998
#define core_leaves_001a4a68 FUN_001a4a68
#define core_leaves_001a4e8c FUN_001a4e8c
#define core_leaves_001a4ea8 FUN_001a4ea8
#define core_accessors_001a4ff4 FUN_001a4ff4
#define core_accessors_001a4ffc FUN_001a4ffc
#define core_accessors_001a51cc FUN_001a51cc
#define core_accessors_001a530c FUN_001a530c
#define core_accessors_001a5314 FUN_001a5314
#define core_accessors_001a531c FUN_001a531c
#define core_accessors_001a5324 FUN_001a5324
#define core_thunks_001a7244 FUN_001a7244
#define core_trivial_001af404 FUN_001af404
#define core_thunks_001af410 FUN_001af410
#define core_thunks_001af95c FUN_001af95c
#define core_factories_001b0108 FUN_001b0108
#define core_factories_001b0158 FUN_001b0158
#define core_trivial_001b07f4 FUN_001b07f4
#define core_thunks_001b0800 FUN_001b0800
#define core_factories_001b0cc0 FUN_001b0cc0
#define core_factories_001b0d10 FUN_001b0d10
#define core_trivial_001b0fc4 FUN_001b0fc4
#define core_thunks_001b0fd0 FUN_001b0fd0
#define core_factories_001b15e8 FUN_001b15e8
#define core_factories_001b1638 FUN_001b1638
#define core_trivial_001b17e4 FUN_001b17e4
#define core_thunks_001b17f0 FUN_001b17f0
#define core_factories_001b27fc FUN_001b27fc
#define core_factories_001b2b2c FUN_001b2b2c
#define core_trivial_001b52a4 FUN_001b52a4
#define core_thunks_001b52b0 FUN_001b52b0
#define core_factories_001b5878 FUN_001b5878
#define core_factories_001b58c8 FUN_001b58c8
#define core_trivial_001b5e60 FUN_001b5e60
#define core_thunks_001b5e9c FUN_001b5e9c
#define core_thunks_001b6130 FUN_001b6130
#define core_forwarders_001b6380 FUN_001b6380
#define core_trivial_001b63dc FUN_001b63dc
#define core_thunks_001b63e8 FUN_001b63e8
#define core_thunks_001b6c2c FUN_001b6c2c
#define core_thunks_001b6c34 FUN_001b6c34
#define core_thunks_001b6c3c FUN_001b6c3c
#define core_thunks_001b6c44 FUN_001b6c44
#define core_thunks_001b95d4 FUN_001b95d4
#define core_thunks_001b9660 FUN_001b9660
#define core_trivial_001ba7f0 FUN_001ba7f0
#define core_thunks_001ba7fc FUN_001ba7fc
#define core_factories_001bace4 FUN_001bace4
#define core_factories_001bbeb0 FUN_001bbeb0
#define core_thunks_001bd5f4 FUN_001bd5f4
#define core_thunks_001bd5fc FUN_001bd5fc
#define core_thunks_001bd60c FUN_001bd60c
#define core_constructors_001bd614 FUN_001bd614
#define core_forwarders_001bd6c8 FUN_001bd6c8
#define core_trivial_001bd6e8 FUN_001bd6e8
#define core_thunks_001bd6f4 FUN_001bd6f4
#define core_factories_001bea38 FUN_001bea38
#define core_factories_001bea88 FUN_001bea88
#define core_trivial_001bf5f0 FUN_001bf5f0
#define core_thunks_001bf62c FUN_001bf62c
#define core_trivial_001c00a0 FUN_001c00a0
#define core_thunks_001c00dc FUN_001c00dc
#define core_trivial_001c00f4 FUN_001c00f4
#define core_trivial_001c0100 FUN_001c0100
#define core_thunks_001c013c FUN_001c013c
#define core_thunks_001c0558 FUN_001c0558
#define core_accessors_001c0ba8 FUN_001c0ba8
#define core_accessors_001c0fd4 FUN_001c0fd4
#define core_factories_001c6680 FUN_001c6680
#define core_trivial_001c66c0 FUN_001c66c0
#define core_thunks_001c66cc FUN_001c66cc
#define core_factories_001c7b48 FUN_001c7b48
#define core_factories_001c7b98 FUN_001c7b98
#define core_leaves_001c7f68 FUN_001c7f68
#define core_leaves_001c7f70 FUN_001c7f70
#define core_chains_001c8040 FUN_001c8040
#define core_factories_001c86c0 FUN_001c86c0
#define core_trivial_001c8898 FUN_001c8898
#define core_thunks_001c88d4 FUN_001c88d4
#define core_accessors_001c8a54 FUN_001c8a54
#define core_factories_001cc860 FUN_001cc860
#define core_factories_001ccba0 FUN_001ccba0
#define core_trivial_001d0ca0 FUN_001d0ca0
#define core_thunks_001d0cdc FUN_001d0cdc
#define core_trivial_001d0ff8 FUN_001d0ff8
#define core_thunks_001d1034 FUN_001d1034
#define core_trivial_001d1458 FUN_001d1458
#define core_thunks_001d1494 FUN_001d1494
#define core_factories_00218020 FUN_00218020
#define core_trivial_002180b0 FUN_002180b0
#define core_thunks_002180bc FUN_002180bc
#define core_accessors_002180f4 FUN_002180f4
#define core_factories_002189f0 FUN_002189f0
#define core_trivial_0021c814 FUN_0021c814
#define core_thunks_0021c820 FUN_0021c820
#define core_factories_0021cb40 FUN_0021cb40
#define core_factories_0021ce80 FUN_0021ce80
#define core_destructors_0021cfdc FUN_0021cfdc
#define core_trivial_0021d4c8 FUN_0021d4c8
#define core_thunks_0021d4d4 FUN_0021d4d4
#define core_factories_0021d690 FUN_0021d690
#define core_factories_0021d8e8 FUN_0021d8e8
#define core_destructors_0021da80 FUN_0021da80
#define core_trivial_0021de28 FUN_0021de28
#define core_thunks_0021de34 FUN_0021de34
#define core_thunks_0021df8c FUN_0021df8c
#define core_factories_0021e304 FUN_0021e304
#define core_destructors_0021e38c FUN_0021e38c
#define core_trivial_0021f79c FUN_0021f79c
#define core_thunks_0021f8a0 FUN_0021f8a0
#define core_thunks_0021f97c FUN_0021f97c
#define core_accessors_0021fa1c FUN_0021fa1c
#define core_accessors_0021fa2c FUN_0021fa2c
#define core_accessors_0021fa34 FUN_0021fa34
#define core_accessors_0021fba0 FUN_0021fba0
#define core_accessors_00221054 FUN_00221054
#define core_factories_00221208 FUN_00221208
#define core_factories_00221258 FUN_00221258
#define core_trivial_00226110 FUN_00226110
#define core_thunks_0022614c FUN_0022614c
#define core_thunks_00226218 FUN_00226218
#define core_factories_00226420 FUN_00226420
#define core_factories_00226470 FUN_00226470
#define core_forwarders_002264b0 FUN_002264b0
#define core_trivial_00229108 FUN_00229108
#define core_thunks_00229114 FUN_00229114
#define core_accessors_002291b8 FUN_002291b8
#define core_factories_00229a98 FUN_00229a98
#define core_factories_00229ae8 FUN_00229ae8
#define core_trivial_00229da0 FUN_00229da0
#define core_thunks_00229dac FUN_00229dac
#define core_trivial_0022d5f0 FUN_0022d5f0
#define core_thunks_0022d5fc FUN_0022d5fc
#define core_factories_0022d908 FUN_0022d908
#define core_factories_0022da88 FUN_0022da88
#define core_trivial_0022dcbc FUN_0022dcbc
#define core_thunks_0022dcc8 FUN_0022dcc8
#define core_constructors_0022dd30 FUN_0022dd30
#define core_trivial_0022dd60 FUN_0022dd60
#define core_factories_0022e224 FUN_0022e224
#define core_trivial_0022e264 FUN_0022e264
#define core_thunks_0022e270 FUN_0022e270
#define core_factories_0022ea94 FUN_0022ea94
#define core_factories_0022eae4 FUN_0022eae4
#define core_trivial_0022f09c FUN_0022f09c
#define core_thunks_0022f0d8 FUN_0022f0d8
#define core_factories_0022f7a8 FUN_0022f7a8
#define core_trivial_00230088 FUN_00230088
#define core_thunks_002300c4 FUN_002300c4
#define core_leaves_002300cc FUN_002300cc
#define core_leaves_002300d4 FUN_002300d4
#define core_trivial_00230d34 FUN_00230d34
#define core_thunks_00230d40 FUN_00230d40
#define core_factories_00232cec FUN_00232cec
#define core_trivial_00232d2c FUN_00232d2c
#define core_thunks_00232d38 FUN_00232d38
#define core_factories_002330ac FUN_002330ac
#define core_factories_002330fc FUN_002330fc
#define core_destructors_002331d8 FUN_002331d8
#define core_trivial_002335f0 FUN_002335f0
#define core_thunks_0023362c FUN_0023362c
#define core_factories_00233c2c FUN_00233c2c
#define core_factories_00233c7c FUN_00233c7c
#define core_trivial_00233d0c FUN_00233d0c
#define core_thunks_00233d18 FUN_00233d18
#define core_trivial_00234a2c FUN_00234a2c
#define core_thunks_00234a38 FUN_00234a38
#define core_thunks_00235198 FUN_00235198
#define core_factories_0023543c FUN_0023543c
#define core_factories_0023548c FUN_0023548c
#define core_trivial_002358b0 FUN_002358b0
#define core_thunks_002358bc FUN_002358bc
#define core_thunks_002359c0 FUN_002359c0
#define core_factories_00235d1c FUN_00235d1c
#define core_factories_00235d6c FUN_00235d6c
#define core_destructors_00235de4 FUN_00235de4
#define core_trivial_002362cc FUN_002362cc
#define core_thunks_002362d8 FUN_002362d8
#define core_accessors_00236310 FUN_00236310
#define core_leaves_00236318 FUN_00236318
#define core_leaves_00236320 FUN_00236320
#define core_leaves_00236328 FUN_00236328
#define core_leaves_00236338 FUN_00236338
#define core_leaves_00236340 FUN_00236340
#define core_thunks_0023690c FUN_0023690c
#define core_thunks_0023691c FUN_0023691c
#define core_factories_00236b20 FUN_00236b20
#define core_factories_002371e0 FUN_002371e0
#define core_trivial_00238b38 FUN_00238b38
#define core_thunks_00238b74 FUN_00238b74
#define core_destructors_00239150 FUN_00239150
#define core_trivial_002396cc FUN_002396cc
#define core_thunks_002396d8 FUN_002396d8
#define core_thunks_00239718 FUN_00239718
#define core_factories_0023a66c FUN_0023a66c
#define core_factories_0023a6bc FUN_0023a6bc
#define core_trivial_0023a980 FUN_0023a980
#define core_trivial_0023a98c FUN_0023a98c
#define core_trivial_0023a998 FUN_0023a998
#define core_trivial_0023a9a4 FUN_0023a9a4
#define core_thunks_0023aa60 FUN_0023aa60
#define core_thunks_0023ab18 FUN_0023ab18
#define core_thunks_0023abd8 FUN_0023abd8
#define core_thunks_0023ad6c FUN_0023ad6c
#define core_factories_0023b848 FUN_0023b848
#define core_factories_0023b8e8 FUN_0023b8e8
#define core_factories_0023b988 FUN_0023b988
#define core_factories_0023c244 FUN_0023c244
#define core_factories_0023c294 FUN_0023c294
#define core_trivial_0023cad0 FUN_0023cad0
#define core_trivial_0023cadc FUN_0023cadc
#define core_thunks_0023cae8 FUN_0023cae8
#define core_thunks_0023cb20 FUN_0023cb20
#define core_thunks_0023cc14 FUN_0023cc14
#define core_thunks_0023cc24 FUN_0023cc24
#define core_thunks_0023cc34 FUN_0023cc34
#define core_thunks_0023cc44 FUN_0023cc44
#define core_factories_0023d0c8 FUN_0023d0c8
#define core_factories_0023d48c FUN_0023d48c
#define core_factories_0023f1f8 FUN_0023f1f8
#define core_factories_0023f248 FUN_0023f248
#define core_trivial_0023fc90 FUN_0023fc90
#define core_thunks_0023fc9c FUN_0023fc9c
#define core_refcount_00257930 FUN_00257930
#define core_refcount_00257970 FUN_00257970
#define core_refcount_002579ec FUN_002579ec
#define core_refcount_00257a08 FUN_00257a08
#define core_refcount_00257a28 FUN_00257a28
#define core_refcount_00257a78 FUN_00257a78
#define core_refcount_00257ab8 FUN_00257ab8
#define core_refcount_00257ad8 FUN_00257ad8

void core_trivial_00000514(void);
void core_thunks_000017a8(void);
void core_trivial_00001b80(void);
void core_trivial_00001b88(void);
u32 core_trivial_00004518(void);
u32 core_thunks_00004524(void);
void core_trivial_00005730(void);
void core_trivial_00005738(void);
u32 core_trivial_00005aec(void);
u32 core_thunks_00005b28(void);
u32 core_factories_00006414(void *out);
u32 core_factories_00006464(GtCoreHolder *out);
u32 core_trivial_000064f4(void);
u32 core_thunks_00006530(void);
u32 core_factories_00006814(void *out);
u32 core_factories_00006864(GtCoreHolder *out);
u32 core_trivial_00006a10(void);
u32 core_thunks_00006a4c(void);
u32 core_factories_000074ec(void *out);
u32 core_factories_0000753c(GtCoreHolder *out);
u32 core_trivial_000075cc(void);
u32 core_accessors_00007638(void);
u32 core_thunks_00007640(void);
u32 core_factories_00007c78(void *out);
u32 core_trivial_0000962c(void);
u32 core_thunks_00009668(void);
u32 core_factories_0000994c(void *out);
u32 core_factories_0000999c(GtCoreHolder *out);
u32 core_trivial_00009b48(void);
u32 core_thunks_00009b84(void);
void core_leaves_00009e40(GtCoreU8_8 *self);
u32 core_factories_0000be04(void *out);
u32 core_factories_0000be54(GtCoreHolder *out);
u32 core_trivial_00013918(void);
u32 core_thunks_00013a4c(void);
u32 core_accessors_00013a54(GtCoreU32_14 *self);
u32 core_leaves_00013b08(void);
u32 core_accessors_00013dc8(GtCoreU32_14 *self);
u32 core_trivial_0002062c(void);
u32 core_thunks_00020668(void);
u32 core_factories_00020fc0(void *out);
u32 core_trivial_000252d0(void);
u32 core_thunks_0002530c(void);
u32 core_accessors_000254d0(GtCoreU32_18 *self);
u32 core_thunks_00025680(void *object1, void *object2);
u32 core_factories_00029918(void *out);
u32 core_factories_000299b8(GtCoreHolder *out);
u32 core_trivial_000310a0(void);
u32 core_thunks_000310ac(void);
void core_leaves_000310e4(GtCoreU32_78 *self, u32 value);
u32 core_factories_00031710(void *out);
u32 core_factories_00031760(GtCoreHolder *out);
u32 core_trivial_00031934(void);
u32 core_thunks_00031940(void);
u32 core_thunks_00031aa8(void *object1, void *object2);
u32 core_factories_00031d30(void *out);
u32 core_factories_00031ddc(GtCoreHolder *out);
u32 core_trivial_000333f4(void);
u32 core_thunks_00033430(void);
const void * core_constructors_00033468(GtCoreVtObject *self, u32 a1, u32 a2, u32 a3);
u32 core_factories_00033980(void *out);
u32 core_factories_00033a2c(GtCoreHolder *out);
u32 core_trivial_00034d64(void);
u32 core_thunks_00034da0(void);
u64 core_forwarders_00034da8(u32 a0, u32 a1, u32 a2, u32 a3);
u32 core_accessors_00034dc4(GtCoreU32_14 *self);
u64 core_forwarders_00034e4c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 core_factories_000362f4(void *out);
u32 core_factories_00036344(GtCoreHolder *out);
u32 core_trivial_0003d738(void);
u32 core_thunks_0003d774(void);
u32 core_accessors_0003d77c(GtCoreU32_14 *self);
u32 core_factories_0003f2e0(void *out);
u32 core_trivial_0003f3c0(void);
u32 core_thunks_0003f3fc(void);
u32 core_accessors_0003f404(GtCoreU32_14 *self);
u32 core_factories_000402e8(void *out);
u32 core_factories_00040338(GtCoreHolder *out);
u32 core_trivial_000405f0(void);
u32 core_thunks_0004062c(void);
u32 core_accessors_00040634(GtCoreU32_14 *self);
u32 core_factories_00041444(void *out);
u32 core_factories_00041494(GtCoreHolder *out);
u32 core_trivial_00041754(void);
u32 core_thunks_00041790(void);
u32 core_accessors_00041798(GtCoreU32_14 *self);
u32 core_factories_000421e4(void *out);
u32 core_factories_00042234(GtCoreHolder *out);
u32 core_trivial_00042e0c(void);
u32 core_thunks_00042e48(void);
u32 core_accessors_00042e50(GtCoreU32_14 *self);
u32 core_accessors_00042ec8(GtCoreU32_14 *self);
u32 core_factories_00044bb0(void *out);
u32 core_factories_00044e78(GtCoreHolder *out);
u32 core_trivial_00048458(void);
u32 core_thunks_00048494(void);
u32 core_factories_00048b08(void *out);
u32 core_factories_00048b58(GtCoreHolder *out);
u32 core_trivial_00049394(void);
u32 core_thunks_000493d0(void);
u32 core_accessors_000493d8(GtCoreU32_14 *self);
u32 core_accessors_00049448(GtCoreU32_14 *self);
u32 core_factories_0004b42c(void *out);
u32 core_factories_0004b47c(GtCoreHolder *out);
u32 core_trivial_00050634(void);
u32 core_thunks_00050670(void);
u32 core_accessors_00050678(GtCoreU32_14 *self);
u32 core_accessors_000506f0(GtCoreU32_14 *self);
u32 core_factories_00050d34(void *out);
u32 core_factories_00051698(GtCoreHolder *out);
u32 core_trivial_000546b4(void);
u32 core_thunks_000546f0(void);
u32 core_factories_00054d40(void *out);
u32 core_factories_00054d90(GtCoreHolder *out);
u32 core_accessors_00057be8(GtCoreU32_4 *self, u32 a1, u32 a2, u32 a3);
u32 core_accessors_000582b4(GtCorePtr_0 *self);
u32 core_accessors_000582c0(GtCoreU32_4 *self, u32 a1, u32 a2, u32 a3);
void core_leaves_00059478(GtCoreU32_28 *self, u32 value);
void core_accessors_0005a314(GtCoreU32_0 *self, float a, float b, float c, float d, float e);
u32 core_accessors_0005a414(GtCoreU32_0 *self, u32 a1, u32 a2, u32 a3);
u32 core_accessors_0005a41c(GtCoreU32_0 *self, u32 a1, u32 a2, u32 a3);
u32 core_accessors_0005a710(GtCoreU32_0 *self);
u32 core_accessors_0005adbc(GtCorePtr_0 *self);
u32 core_accessors_0005add4(GtCorePtr_0 *self);
u32 core_accessors_0005adec(GtCorePtr_0 *self);
u32 core_accessors_0005adf8(GtCorePtr_0 *self);
u32 core_accessors_0005ae4c(GtCoreU32_0 *self);
GtCoreU32_3f98 * core_chained_0005afe0(GtCorePtr_0 *self, u32 value);
GtCoreU32_3f9c * core_chained_0005afec(GtCorePtr_0 *self, u32 value);
float core_accessors_0005b07c(GtCorePtr_0 *self);
u32 core_accessors_0005b0b8(GtCoreU32_0 *self, u32 a1, u32 a2, u32 a3);
u32 core_accessors_0005c050(GtCoreU32_0 *self);
void core_accessors_0005cad0(GtCoreU32_0 *self, u32 a1, u32 a2, u32 a3);
u32 core_leaves_00061f44(GtCoreU8_18 *self);
u32 core_leaves_00061f60(GtCoreU8_19 *self);
void core_trivial_00062398(void);
u32 core_leaves_000626e8(void);
void core_trivial_00062908(void);
void core_trivial_00062910(void);
u32 core_accessors_00062960(void);
u32 core_leaves_00062970(GtCoreU8_3fcc *self);
u32 core_accessors_000629d4(void);
void core_trivial_0006523c(void);
u32 core_accessors_00066280(GtCoreU32_4 *self, u32 a1, u32 a2, u32 a3);
u8 * core_leaves_00066948(GtCoreOpaque *self);
GtCoreU32_34 * core_chained_00066f24(GtCorePtr_4 *self, u32 value);
GtCoreU32_44 * core_chained_00066f3c(GtCorePtr_4 *self, u32 value);
GtCoreU32_80 * core_chained_00066f48(GtCorePtr_4 *self, u32 value);
u8 * core_chained_00066fa8(GtCorePtr_4 *self);
GtCoreU32_7c * core_chained_00067074(GtCorePtr_4 *self, u32 value);
u32 core_chained_00067080(GtCorePtr_4 *self);
GtCoreU32_6c * core_chained_00067098(GtCorePtr_4 *self, u32 value);
GtCoreF32_148 * core_chained_000670ec(GtCorePtr_4 *self, float value);
u32 core_leaves_000672c4(void);
u32 core_accessors_000672e0(GtCoreU32_4 *self, u32 a1, u32 a2, u32 a3);
GtCoreU32_c * core_chained_000672e8(GtCorePtr_4 *self, u32 value);
u32 core_accessors_0006731c(GtCoreU32_4 *self);
u8 * core_chained_00067438(GtCorePtr_4 *self);
u32 core_thunks_000679a4(void *object1, u32 value2, u32 value3);
u32 core_chained_00067aec(GtCorePtr_4 *self);
void core_accessors_00067d48(GtCoreU32_4 *self, u32 a1, u32 a2, u32 a3);
void core_trivial_0006b82c(void);
u32 core_accessors_0006b834(void);
void core_trivial_0006b844(void);
void core_trivial_0006b84c(void);
void core_trivial_0006b854(void);
void core_trivial_0006b86c(void);
u32 core_accessors_0006b874(void);
void core_trivial_0006b884(void);
void core_trivial_0006b894(void);
void core_trivial_0006b89c(void);
void core_trivial_0006b8ac(void);
void core_trivial_0006b8b4(void);
void core_trivial_0006b8bc(void);
u32 core_leaves_0006b8c4(void);
void core_trivial_0006b8cc(void);
u32 core_accessors_0006b8d4(void);
u32 core_accessors_0006b8dc(void);
void core_trivial_0006b8e4(void);
u32 core_accessors_0006c3ac(GtCoreU32_c *self);
GtCoreF32_30 * core_chained_0006c464(GtCorePtr_c *self, float value);
GtCoreF32_34 * core_chained_0006c470(GtCorePtr_c *self, float value);
GtCoreF32_38 * core_chained_0006c47c(GtCorePtr_c *self, float value);
GtCoreU32_10 * core_chained_0006e3dc(GtCorePtr_5c *self, u32 value);
u8 * core_chained_0006e3e8(GtCorePtr_5c *self);
GtCoreU32_8 * core_chained_0006f8dc(GtCorePtr_c *self, u32 value);
void core_accessors_00071088(GtCoreU32_0 *self, u32 a1, u32 a2, u32 a3);
GtCoreU32_4 * core_chained_00071108(GtCorePtr_0 *self, u32 value);
u8 * core_leaves_00071524(GtCoreOpaque *self);
void core_accessors_00076c3c(float fvalue, GtCoreU32_4 *self, u32 a1);
void core_accessors_00076cb0(GtCoreU32_4 *self, u32 a1, u32 a2, u32 a3);
GtCoreU32_8 * core_chained_00076cd0(GtCorePtr_4 *self, u32 value);
void core_accessors_000771ec(GtCoreU32_4 *self, u32 a1, u32 a2, u32 a3);
u32 core_forwarders_00077eb0(GtCoreVtObject *self, u32 a1, u32 a2, u32 a3);
void core_leaves_00077ef4(GtCoreU32_14 *self, u32 value);
void core_accessors_000785a4(GtCoreU32_4 *self, u32 a1, u32 a2, u32 a3);
u32 core_thunks_00078894(u32 value1, u32 value2);
void core_accessors_000788e8(GtCoreU32_0 *self, u32 a1, u32 a2, u32 a3);
u8 * core_chained_00078900(GtCorePtr_4 *self);
void core_trivial_0007890c(void);
void core_trivial_00078914(void);
void core_trivial_00078930(void);
void core_trivial_00078968(void);
void core_trivial_00078998(void);
void core_trivial_000789c8(void);
void core_trivial_000789f8(void);
void core_thunks_000794e4(void *object1);
void core_trivial_0007a260(void);
u32 core_accessors_0007a270(void);
GtCoreF32_16e4 * core_chained_0007dd04(GtCorePtr_c *self, float value);
void core_trivial_00081280(void);
void core_accessors_000812b4(GtCoreU32_c *self, u32 a1, u32 a2, u32 a3);
void core_accessors_000812bc(GtCoreU32_c *self, u32 a1, u32 a2, u32 a3);
void core_accessors_0008198c(GtCoreU32_c *self, u32 a1, u32 a2, u32 a3);
void core_thunks_00083f0c(void *object1, void *object2, void *object3);
u32 core_accessors_0008ab74(GtCorePtr_0 *self);
u32 core_accessors_0008ab90(GtCorePtr_0 *self);
u32 core_accessors_0008ab9c(GtCoreU32_0 *self);
u32 core_accessors_0008abbc(GtCoreU32_0 *self);
u32 core_accessors_0008abc8(GtCoreU32_0 *self);
u32 core_accessors_0008abd4(GtCoreU32_0 *self);
void core_trivial_0008b3e0(void);
void core_chained_0008b53c(GtCorePair_0_4 *self, u32 first, u32 second);
u32 core_accessors_0008b548(GtCoreU32_0 *self);
u32 core_accessors_0008b550(GtCoreU32_0 *self);
u32 core_thunks_0008c52c(void *object1);
void core_leaves_0008d0b8(GtCoreU8_6b *self);
u64 core_forwarders_0008d124(u32 a0, u32 a1, u32 a2, u32 a3);
u32 core_thunks_0008d2cc(void *object1);
u32 core_accessors_0008d5c8(GtCoreU32_0 *self);
void core_accessors_0008d5e8(GtCoreU32_0 *self, u32 a1, u32 a2, u32 a3);
u32 core_accessors_0008d5f0(GtCoreU32_0 *self, u32 a1, u32 a2, u32 a3);
u32 core_accessors_0008d600(GtCoreU32_0 *self, u32 a1, u32 a2, u32 a3);
u32 core_accessors_0008d644(GtCoreU32_0 *self);
void core_accessors_0008d6c0(GtCoreU32_0 *self, u32 a1, u32 a2, u32 a3);
u32 core_accessors_0008e138(GtCoreU32_0 *self, u32 a1, u32 a2, u32 a3);
void core_accessors_0008f64c(GtCoreU32_0 *self, u32 a1, u32 a2, u32 a3);
void core_trivial_0008f654(void);
void core_accessors_0008f65c(GtCoreU32_0 *self, u32 a1, u32 a2, u32 a3);
u32 core_accessors_0008f664(GtCoreU32_0 *self, u32 a1, u32 a2, u32 a3);
void core_accessors_0008f66c(GtCoreU32_0 *self, u32 a1, u32 a2, u32 a3);
u32 core_accessors_0008f684(GtCoreU32_0 *self, u32 a1, u32 a2, u32 a3);
void core_accessors_0008f68c(GtCoreU32_0 *self, u32 a1, u32 a2, u32 a3);
void core_accessors_0008f694(GtCoreU32_0 *self, u32 a1, u32 a2, u32 a3);
void core_accessors_0008f69c(GtCoreU32_0 *self, float a, float b);
u32 core_accessors_0008f6dc(GtCoreU32_0 *self, u32 a1, u32 a2, u32 a3);
void core_accessors_0008f87c(GtCoreU32_0 *self, u32 a1, u32 a2, u32 a3);
u32 core_accessors_0008fd14(GtCorePtr_0 *self);
u32 core_accessors_000900e4(GtCoreU32_0 *self);
u32 core_accessors_000900ec(GtCoreU32_0 *self);
u32 core_accessors_00090140(GtCoreU32_0 *self);
u32 core_accessors_00090170(GtCoreU32_0 *self);
u32 core_leaves_00090b60(u32 a0, u32 a1);
u32 core_leaves_00090b68(u32 a0, u32 a1);
void core_trivial_00092cb8(void);
void core_trivial_00092cc0(void);
u32 core_thunks_00092e30(void *object1);
u32 core_accessors_00092fb0(GtCoreU32_0 *self);
u32 core_accessors_00092fb8(GtCoreU32_0 *self);
u32 core_accessors_000930e0(GtCoreU32_0 *self);
u32 core_leaves_000935c8(void);
u32 core_thunks_000944c4(void *object1, u32 value2, u32 value3);
u32 core_thunks_000944cc(void *object1, u32 value2, u32 value3);
u32 core_thunks_000944d4(void *object1, u32 value2);
void core_leaves_0009467c(GtCoreU32_3c *self, u32 value);
void core_leaves_00094684(GtCoreU32_40 *self, u32 value);
void core_trivial_00094eb0(void);
u32 core_leaves_000992a0(GtCoreU8_2 *self);
void core_chained_0009d408(GtCorePair_24_28 *self, u32 first, u32 second);
void core_leaves_0009ff90(GtCoreU32_310 *self);
u64 core_forwarders_000a01fc(u32 a0, u32 a1, u32 a2, u32 a3);
u32 core_accessors_000a029c(GtCoreU32_1e4 *self);
float core_accessors_000a02a8(GtCorePtr_1e4 *self);
u32 core_leaves_000a1740(void);
u32 core_thunks_000a17fc(void);
u32 core_accessors_000a1984(GtCorePtr_0 *self);
u32 core_accessors_000a1d0c(GtCorePtr_0 *self);
void core_accessors_000a1e54(GtCoreU32_0 *self, u32 a1, u32 a2, u32 a3);
u32 core_accessors_000a2ab4(GtCoreU32_0 *self, u32 a1, u32 a2, u32 a3);
u32 core_leaves_000a2c68(void);
u32 core_leaves_000a2c70(void);
u32 core_thunks_000a2c78(void);
void core_accessors_000a319c(GtCoreU32_0 *self, u32 a1, u32 a2, u32 a3);
u32 core_accessors_000a6ae0(GtCoreU32_0 *self, void *object, float a, float b, float c, float d);
void core_accessors_000a7024(GtCoreU32_0 *self, u32 a1, u32 a2, u32 a3);
void core_chained_000ab2a4(GtCorePair_18_1c *self, u32 first, u32 second);
u32 core_accessors_000ad330(void);
u32 core_leaves_000ad340(void);
u32 core_thunks_000ad348(u32 value1);
u32 core_thunks_000ad3c4(void);
u32 core_thunks_000ad8a8(u32 value1);
void core_trivial_000b0638(void);
void core_leaves_000b1d30(GtCoreU32_188 *self);
void core_thunks_000b1d94(void *object1);
void core_thunks_000b35d0(void *object1, void *object2);
void core_thunks_000b422c(void *object1, void *object2, u32 value3);
void core_thunks_000b73f0(void *object1, void *object2, void *object3, void *object4, void *object5, u32 value6);
void core_thunks_000bee18(void *object1);
u32 core_leaves_000caf48(GtCoreU8_95 *self);
void core_leaves_000caf50(GtCoreU8_95 *self, u32 value);
void core_leaves_000caf58(GtCoreU8_94 *self, u32 value);
u32 core_accessors_000caf60(GtCoreU32_bc *self);
u32 core_accessors_000caf68(GtCoreU32_a8 *self);
u32 core_accessors_000caf70(GtCoreU32_ac *self);
u32 core_accessors_000caf78(GtCoreU32_a0 *self);
u32 core_accessors_000caf80(GtCoreU32_e0 *self);
u32 core_accessors_000cb6d0(GtCoreU32_128 *self);
u32 core_accessors_000cba8c(GtCoreU32_124 *self);
u32 core_accessors_000cba94(GtCoreU32_12c *self);
void core_thunks_000cc578(void *object1);
void core_trivial_000cde0c(void);
void core_trivial_000cde78(void);
void core_trivial_000cdf60(void);
void core_chained_000cea68(GtCorePair_0_4 *self, u32 first, u32 second);
void core_leaves_000cebc0(GtCoreU32_0 *self, u32 value);
float core_accessors_000cec28(GtCoreU32_0 *self, u32 a1, u32 a2, u32 a3);
u32 core_accessors_000d07d4(void);
void core_trivial_000d07dc(void);
u32 core_leaves_000d07e4(void);
u32 core_leaves_000d0808(void);
u32 core_thunks_000d0e34(void *object1, u32 value2);
u32 core_accessors_000d2910(void);
u32 core_leaves_000d299c(void);
u32 core_leaves_000d3f94(void);
u32 core_accessors_000d5cc4(void);
u32 core_leaves_000d5e58(GtCoreU8_1e *self);
u32 core_accessors_000d5f80(GtCoreU32_59c *self);
u32 core_leaves_000d60b4(void);
u32 core_accessors_000d6160(GtCoreU32_5a4 *self);
u32 core_accessors_000d6168(GtCoreU32_5a0 *self);
u32 core_accessors_000d64b0(GtCoreU32_14 *self, u32 a1, u32 a2, u32 a3);
void core_chained_000d6770(GtCorePair_118_124 *self, u32 first, u32 second);
void core_chained_000d677c(GtCorePair_11c_128 *self, u32 first, u32 second);
void core_accessors_000d67e8(GtCoreU32_618 *self, u32 a1, u32 a2, u32 a3);
u32 core_leaves_000d6a84(GtCoreU8_1c *self);
void core_leaves_000d6d00(GtCoreU32_3c *self, u32 value);
void core_leaves_000d6d9c(GtCoreU8_44 *self, u32 value);
void core_leaves_000d6dac(GtCoreU32_40 *self, u32 value);
void core_leaves_000d6f70(GtCoreU32_14c *self, u32 value);
void core_leaves_000d6f78(GtCoreU32_5d4 *self, u32 value);
void core_leaves_000d6f80(GtCoreU32_5d0 *self, u32 value);
u32 core_accessors_000d6f88(GtCoreU32_5d0 *self);
u32 core_accessors_000d75c4(GtCoreU32_14 *self, u32 a1, u32 a2, u32 a3);
void core_leaves_000d75cc(GtCoreU32_5cc *self, u32 value);
void core_chained_000e0114(GtCorePair_0_4 *self, u32 first, u32 second);
u32 core_thunks_000e0160(void);
u32 core_accessors_000e08a4(GtCorePtr_0 *self);
void core_accessors_000e09c8(GtCoreU32_0 *self, u32 a1, u32 a2, u32 a3);
void core_accessors_000e09d0(GtCoreU32_0 *self, u32 a1, u32 a2, u32 a3);
void core_accessors_000e09e4(GtCoreU32_0 *self, u32 a1, u32 a2, u32 a3);
u64 core_forwarders_000e1218(u32 a0, u32 a1, u32 a2, u32 a3);
void core_trivial_000e3688(void);
void core_trivial_000e3690(void);
void core_trivial_000e3698(void);
void core_leaves_000e37a4(GtCoreU32_10 *self, u32 value);
void core_trivial_000e37ac(void);
void core_trivial_000e37c0(void);
u32 core_accessors_000e3f14(GtCoreU32_2b8 *self);
void core_trivial_000e44b0(void);
u32 core_forwarders_000e7168(GtCoreVtObject *self, u32 a1, u32 a2, u32 a3);
u32 core_accessors_000e8ac8(void);
u32 core_accessors_000eaeb0(GtCoreU32_0 *self);
void core_trivial_000eb408(void);
void core_trivial_000eb418(void);
void core_trivial_000eb428(void);
void core_trivial_000eb430(void);
void core_trivial_000eb438(void);
void core_thunks_000eb51c(void *object1);
u32 core_leaves_000eb910(GtCoreU8_c8 *self);
u32 core_leaves_000eced8(void);
u32 core_leaves_000ecff8(void);
void core_thunks_000ed308(u32 value1);
u8 * core_chained_000f0aa0(GtCorePtr_0 *self);
void core_destructors_000f2250(GtCoreVtObject *self);
void core_forwarders_000f2284(GtCoreVtObject *self, u32 a1, u32 a2, u32 a3);
void core_trivial_000f4914(void);
void core_trivial_000f491c(void);
void core_leaves_000f4938(GtCoreU8_a *self);
void core_trivial_000f4940(void);
void core_thunks_000f9fd8(void *object1);
void core_leaves_000fa2ec(GtCoreU8_9 *self);
u32 core_accessors_000fa388(GtCoreU32_0 *self, u32 a1, u32 a2, u32 a3);
u32 core_accessors_000fa398(GtCorePtr_0 *self);
u32 core_thunks_000fc0bc(u32 value1, u32 value2);
u32 core_thunks_000fc0c4(void *object1, void *object2, void *object3);
void core_accessors_001021d0(GtCoreU32_48 *self, u32 a1, u32 a2, u32 a3);
void core_trivial_0010233c(void);
u32 core_accessors_00103d5c(GtCoreU32_2c *self);
u32 core_accessors_00103d64(void);
void core_accessors_00105998(GtCoreU32_0 *self, u32 a1, u32 a2, u32 a3);
void core_trivial_00106eac(void);
void core_trivial_00106eb4(void);
void core_trivial_00106ebc(void);
void core_trivial_00106ec4(void);
void core_trivial_00106ef0(void);
void core_trivial_00106ef8(void);
u32 core_accessors_00106f40(void);
void core_trivial_00106f48(void);
void core_trivial_00106f70(void);
u32 core_accessors_00106f90(void);
void core_trivial_0010700c(void);
void core_leaves_001073d0(GtCoreU8_e4 *self);
void core_leaves_001073d8(GtCoreU32_5c *self);
void core_trivial_001074fc(void);
void core_trivial_0010cc6c(void);
void core_accessors_0010cc7c(GtCoreU32_0 *self, u32 a1, u32 a2, u32 a3);
void core_accessors_0010d780(GtCoreU32_0 *self, u32 a1, u32 a2, u32 a3);
void core_accessors_0010dd80(GtCoreU32_0 *self, u32 a1, u32 a2, u32 a3);
void core_accessors_0011170c(GtCoreU32_0 *self, u32 a1, u32 a2, u32 a3);
u32 core_accessors_00113840(GtCoreU32_10 *self);
u32 core_leaves_00113890(GtCoreU8_1a *self);
u32 core_accessors_00113938(GtCoreU32_14 *self);
void core_trivial_00113958(void);
void core_trivial_00113960(void);
void core_trivial_00113970(void);
u32 core_accessors_00113e54(GtCoreU32_8 *self, u32 a1, u32 a2, u32 a3);
void core_forwarders_001164c4(GtCoreVtObject *self, u32 a1, u32 a2, u32 a3);
float core_leaves_00116698(GtCoreF32_c *self);
float core_leaves_00116864(GtCoreF32_1c *self);
float core_leaves_00116874(GtCoreF32_10 *self);
void core_forwarders_00118588(GtCoreVtObject *self, u32 a1, u32 a2, u32 a3);
void core_forwarders_001186b0(GtCoreVtObject *self, u32 a1, u32 a2, u32 a3);
void core_leaves_00121b68(GtCoreU32_c *self, u32 value);
void *core_accessors_001220ec(GtCoreU32_1e0 *self, u32 a1, u32 a2, u32 a3);
u32 core_accessors_00123120(GtCoreU32_1fa4 *self);
u32 core_accessors_001235a8(GtCoreU32_1fb0 *self);
u32 core_accessors_001237b4(GtCoreU32_1fa4 *self);
u64 core_forwarders_00123bc8(u32 a0, u32 a1, u32 a2, u32 a3);
void core_thunks_001258c0(void *object1);
void core_trivial_00125978(void);
float core_leaves_001259c8(GtCoreF32_0 *self);
float core_leaves_001259d0(GtCoreF32_4 *self);
const void * core_constructors_00125a08(GtCoreVtObject *self, u32 a1, u32 a2, u32 a3);
void core_forwarders_00125a48(GtCoreVtObject *self, u32 a1, u32 a2, u32 a3);
void core_chained_00125ef8(GtCorePair_0_4 *self, u32 first, u32 second);
void core_trivial_00125f0c(void);
u32 core_thunks_00126978(void *object1);
u32 core_thunks_00127714(u32 value1);
u32 core_thunks_0012771c(u32 value1);
void core_thunks_00127758(u32 value1);
u32 core_leaves_00127768(GtCoreU8_4 *self);
u32 core_accessors_001277e0(GtCoreU32_10 *self);
u8 * core_chained_00127b10(GtCorePtr_260 *self);
void core_thunks_001280b8(void *object1);
void core_destructors_0012bc8c(GtCoreVtObject *self);
u32 core_accessors_0012c2d0(GtCoreU32_8 *self);
u32 core_leaves_0012c4c0(u32 a0, u32 a1);
u32 core_leaves_0012c4c8(u32 a0, u32 a1);
void core_leaves_0012d68c(GtCoreU32_18 *self);
void core_trivial_0012e448(void);
u32 core_leaves_0012e798(void);
u32 core_thunks_0013200c(void *object1);
void core_trivial_00138804(void);
u32 core_accessors_0013a0f4(void);
void core_leaves_00142698(GtCoreU8_0 *self);
u32 core_accessors_00142708(void);
GtCoreF32_778 * core_chained_00143b44(GtCorePtr_8 *self, float value);
float core_accessors_00143b98(GtCorePtr_8 *self);
void core_thunks_00145aec(void *object1);
void core_thunks_00147f50(void *object1);
u32 core_trivial_00148cb8(void);
void core_leaves_00149038(GtCoreU8_c *self, u32 value);
u32 core_accessors_00149048(GtCoreU32_dc *self);
u32 core_trivial_0014a714(void);
u32 core_accessors_001511b0(GtCoreU32_4 *self);
u32 core_accessors_00151894(void);
float core_accessors_001519c4(GtCorePtr_8 *self);
void core_thunks_00154324(void *object1);
u32 core_accessors_00154d40(GtCoreU32_24 *self);
void core_thunks_00154d48(void *object1, u32 value2);
u32 core_accessors_0015535c(void);
u32 core_leaves_0015d474(GtCoreU8_14 *self);
void * core_chains_001601f4(void *self, u32 a1, u32 a2, u32 a3);
u32 core_thunks_00160224(void *object1, u32 value2);
u32 core_trivial_00161418(void);
u32 core_thunks_00161454(void);
u32 core_thunks_00161854(void *object1, void *object2);
u32 core_trivial_00161b18(void);
u32 core_thunks_00161b94(void);
u32 core_accessors_00161bcc(GtCoreU32_50 *self);
u32 core_accessors_00161be0(GtCoreU32_4c *self);
u32 core_accessors_00161ce0(GtCoreU32_4c *self);
u32 core_accessors_00161d98(GtCoreU32_50 *self);
float core_leaves_00163530(GtCoreF32_c8 *self);
float core_leaves_0016462c(GtCoreF32_b8 *self);
u32 core_accessors_00164a38(GtCoreU32_54 *self);
u32 core_accessors_00164e68(GtCoreU32_54 *self);
u32 core_thunks_00165178(void *object1, void *object2);
u32 core_thunks_00165180(void *object1, void *object2);
u32 core_thunks_00165188(void *object1, void *object2);
u32 core_thunks_00165190(void *object1, void *object2);
u32 core_trivial_0016fb48(void);
u32 core_thunks_0016fb54(void);
void core_leaves_0016fb8c(GtCoreU32_18 *self, u32 value);
u32 core_thunks_0016fd98(void *object1, void *object2);
u32 core_thunks_0016fda0(void *object1, void *object2);
u32 core_thunks_0016fdb0(void *object1, void *object2);
u32 core_forwarders_00170124(GtCoreVtObject *self, u32 a1, u32 a2, u32 a3);
u32 core_trivial_001702a4(void);
u32 core_thunks_001702b0(void);
u32 core_factories_00171b30(void *out);
u32 core_factories_00171b80(GtCoreHolder *out);
u32 core_trivial_001727ac(void);
u32 core_thunks_001727b8(void);
u32 core_factories_00172ad4(void *out);
u32 core_factories_00172b24(GtCoreHolder *out);
u32 core_trivial_00172cd0(void);
u32 core_thunks_00172cdc(void);
u32 core_factories_00172ff8(void *out);
u32 core_factories_00173048(GtCoreHolder *out);
u32 core_trivial_0017321c(void);
u32 core_thunks_00173258(void);
u32 core_accessors_00173260(GtCoreU32_180 *self);
u32 core_thunks_00173adc(void *object1, void *object2);
u32 core_thunks_00173ae4(void *object1, void *object2);
void core_trivial_00179578(void);
u32 core_thunks_0017966c(void);
u32 core_trivial_001796c0(void);
u32 core_thunks_001796cc(void);
u32 core_thunks_001799c0(void *object1, void *object2);
u32 core_factories_00179fbc(void *out);
u32 core_factories_0017a00c(GtCoreHolder *out);
u32 core_trivial_0017a284(void);
u32 core_thunks_0017a290(void);
u8 * core_leaves_0017a2c8(GtCoreOpaque *self);
u32 core_factories_0017f02c(void *out);
u32 core_factories_0017f07c(GtCoreHolder *out);
u32 core_trivial_00184ed8(void);
u32 core_thunks_00184ee4(void);
u32 core_leaves_00184f1c(GtCoreU8_1ea *self);
void core_leaves_00184f24(GtCoreU8_1ea *self, u32 value);
u32 core_trivial_00189810(void);
u32 core_thunks_0018981c(void);
u32 core_trivial_0018d5f0(void);
u32 core_thunks_0018d5fc(void);
u32 core_trivial_0018dacc(void);
u32 core_thunks_0018dad8(void);
u32 core_factories_0018e0e0(void *out);
u32 core_factories_0018e130(GtCoreHolder *out);
u32 core_trivial_0018e2dc(void);
u32 core_thunks_0018e2e8(void);
u32 core_factories_0018f018(void *out);
u32 core_factories_0018f068(GtCoreHolder *out);
u32 core_trivial_0018f234(void);
u32 core_thunks_0018f240(void);
u32 core_thunks_0018fbf4(void *object1, void *object2);
u32 core_trivial_00190488(void);
u32 core_thunks_00190494(void);
u32 core_thunks_001908f4(void *object1, void *object2);
u32 core_factories_00190adc(void *out);
u32 core_factories_00190b2c(GtCoreHolder *out);
u32 core_trivial_00190f90(void);
u32 core_thunks_00190f9c(void);
u32 core_thunks_0019137c(void *object1, void *object2);
u32 core_trivial_00191c6c(void);
u32 core_thunks_00191c78(void);
float core_leaves_00191cb0(GtCoreF32_20 *self);
u8 * core_leaves_00191da8(GtCoreOpaque *self);
u32 core_factories_00194758(void *out);
u32 core_factories_001947a8(GtCoreHolder *out);
u32 core_trivial_00195674(void);
u32 core_thunks_00195680(void);
u32 core_factories_00196360(void *out);
u32 core_factories_001963b0(GtCoreHolder *out);
u32 core_trivial_001968ec(void);
u32 core_thunks_001968f8(void);
u32 core_thunks_00196e08(void *object1, void *object2);
u32 core_trivial_001978ac(void);
u32 core_thunks_001978b8(void);
u32 core_factories_00197c8c(void *out);
u32 core_factories_00197cdc(GtCoreHolder *out);
u32 core_trivial_00198210(void);
u32 core_thunks_0019824c(void);
u32 core_trivial_00199000(void);
u32 core_thunks_0019900c(void);
float core_leaves_00199064(GtCoreF32_120 *self);
float core_leaves_001990a8(GtCoreF32_124 *self);
float core_leaves_001990c8(GtCoreF32_148 *self);
float core_leaves_00199100(GtCoreF32_14c *self);
float core_leaves_00199144(GtCoreF32_128 *self);
float core_leaves_00199164(GtCoreF32_134 *self);
u32 core_factories_0019a024(void *out);
u32 core_trivial_0019c6cc(void);
u32 core_thunks_0019c6d8(void);
u32 core_factories_0019de78(void *out);
u32 core_factories_0019dec8(GtCoreHolder *out);
u32 core_trivial_0019e4e4(void);
u32 core_thunks_0019e4f0(void);
u32 core_thunks_0019e74c(void *object1, void *object2);
u32 core_factories_0019e954(void *out);
u32 core_factories_0019e9a4(GtCoreHolder *out);
u32 core_trivial_0019eb50(void);
u32 core_thunks_0019eb5c(void);
u32 core_thunks_0019f2b4(void *object1, void *object2);
u32 core_factories_001a1cf0(void *out);
u32 core_factories_001a1d40(GtCoreHolder *out);
u32 core_trivial_001a2920(void);
u32 core_thunks_001a292c(void);
u32 core_thunks_001a2a58(void *object1, void *object2);
u32 core_thunks_001a2a68(void *object1, void *object2);
u32 core_trivial_001a48b8(void);
u32 core_thunks_001a48f4(void);
u32 core_accessors_001a48fc(void);
u32 core_accessors_001a4988(GtCoreU32_64 *self);
void core_leaves_001a4990(GtCoreU32_64 *self, u32 value);
void core_leaves_001a4998(GtCoreU32_124 *self, u32 value);
u8 * core_leaves_001a4a68(GtCoreOpaque *self);
float core_leaves_001a4e8c(GtCoreF32_110 *self);
u32 core_leaves_001a4ea8(GtCoreU8_60 *self);
u32 core_accessors_001a4ff4(void);
u32 core_accessors_001a4ffc(void);
u32 core_accessors_001a51cc(GtCoreU32_124 *self);
u32 core_accessors_001a530c(GtCoreU32_14 *self, u32 a1, u32 a2, u32 a3);
void core_accessors_001a5314(GtCoreU32_14 *self, u32 a1, u32 a2, u32 a3);
void core_accessors_001a531c(GtCoreU32_14 *self, u32 a1, u32 a2, u32 a3);
void core_accessors_001a5324(GtCoreU32_14 *self, u32 a1, u32 a2, u32 a3);
u32 core_thunks_001a7244(void *object1, void *object2);
u32 core_trivial_001af404(void);
u32 core_thunks_001af410(void);
u32 core_thunks_001af95c(void *object1, void *object2);
u32 core_factories_001b0108(void *out);
u32 core_factories_001b0158(GtCoreHolder *out);
u32 core_trivial_001b07f4(void);
u32 core_thunks_001b0800(void);
u32 core_factories_001b0cc0(void *out);
u32 core_factories_001b0d10(GtCoreHolder *out);
u32 core_trivial_001b0fc4(void);
u32 core_thunks_001b0fd0(void);
u32 core_factories_001b15e8(void *out);
u32 core_factories_001b1638(GtCoreHolder *out);
u32 core_trivial_001b17e4(void);
u32 core_thunks_001b17f0(void);
u32 core_factories_001b27fc(void *out);
u32 core_factories_001b2b2c(GtCoreHolder *out);
u32 core_trivial_001b52a4(void);
u32 core_thunks_001b52b0(void);
u32 core_factories_001b5878(void *out);
u32 core_factories_001b58c8(GtCoreHolder *out);
u32 core_trivial_001b5e60(void);
u32 core_thunks_001b5e9c(void);
u32 core_thunks_001b6130(void *object1, void *object2);
u32 core_forwarders_001b6380(GtCoreVtObject *self, u32 a1, u32 a2, u32 a3);
u32 core_trivial_001b63dc(void);
u32 core_thunks_001b63e8(void);
u32 core_thunks_001b6c2c(void *object1, void *object2);
u32 core_thunks_001b6c34(void *object1, void *object2);
u32 core_thunks_001b6c3c(void *object1, void *object2);
u32 core_thunks_001b6c44(void *object1, void *object2);
u32 core_thunks_001b95d4(void *object1);
u32 core_thunks_001b9660(void *object1);
u32 core_trivial_001ba7f0(void);
u32 core_thunks_001ba7fc(void);
u32 core_factories_001bace4(void *out);
u32 core_factories_001bbeb0(GtCoreHolder *out);
u32 core_thunks_001bd5f4(void *object1, void *object2);
u32 core_thunks_001bd5fc(void *object1, void *object2);
u32 core_thunks_001bd60c(void *object1, void *object2);
const void * core_constructors_001bd614(GtCoreVtObject *self, u32 a1, u32 a2, u32 a3);
void core_forwarders_001bd6c8(GtCoreVtObject *self, u32 a1, u32 a2, u32 a3);
u32 core_trivial_001bd6e8(void);
u32 core_thunks_001bd6f4(void);
u32 core_factories_001bea38(void *out);
u32 core_factories_001bea88(GtCoreHolder *out);
u32 core_trivial_001bf5f0(void);
u32 core_thunks_001bf62c(void);
u32 core_trivial_001c00a0(void);
u32 core_thunks_001c00dc(void);
u32 core_trivial_001c00f4(void);
u32 core_trivial_001c0100(void);
u32 core_thunks_001c013c(void);
u32 core_thunks_001c0558(u32 value1);
u32 core_accessors_001c0ba8(void);
u32 core_accessors_001c0fd4(GtCoreU32_38 *self);
u32 core_factories_001c6680(GtCoreHolder *out);
u32 core_trivial_001c66c0(void);
u32 core_thunks_001c66cc(void);
u32 core_factories_001c7b48(void *out);
u32 core_factories_001c7b98(GtCoreHolder *out);
u8 * core_leaves_001c7f68(GtCoreOpaque *self);
u8 * core_leaves_001c7f70(GtCoreOpaque *self);
void * core_chains_001c8040(void *self, u32 a1, u32 a2, u32 a3);
u32 core_factories_001c86c0(void *out);
u32 core_trivial_001c8898(void);
u32 core_thunks_001c88d4(void);
u32 core_accessors_001c8a54(GtCoreU32_198 *self);
u32 core_factories_001cc860(void *out);
u32 core_factories_001ccba0(GtCoreHolder *out);
u32 core_trivial_001d0ca0(void);
u32 core_thunks_001d0cdc(void);
u32 core_trivial_001d0ff8(void);
u32 core_thunks_001d1034(void);
u32 core_trivial_001d1458(void);
u32 core_thunks_001d1494(void);
u32 core_factories_00218020(GtCoreHolder *out);
u32 core_trivial_002180b0(void);
u32 core_thunks_002180bc(void);
u32 core_accessors_002180f4(GtCoreU32_14 *self);
u32 core_factories_002189f0(void *out);
u32 core_trivial_0021c814(void);
u32 core_thunks_0021c820(void);
u32 core_factories_0021cb40(void *out);
u32 core_factories_0021ce80(GtCoreHolder *out);
u32 core_destructors_0021cfdc(GtCoreVtObject *self);
u32 core_trivial_0021d4c8(void);
u32 core_thunks_0021d4d4(void);
u32 core_factories_0021d690(void *out);
u32 core_factories_0021d8e8(GtCoreHolder *out);
u32 core_destructors_0021da80(GtCoreVtObject *self);
u32 core_trivial_0021de28(void);
u32 core_thunks_0021de34(void);
u32 core_thunks_0021df8c(void *object1, void *object2);
u32 core_factories_0021e304(void *out);
u32 core_destructors_0021e38c(GtCoreVtObject *self);
u32 core_trivial_0021f79c(void);
u32 core_thunks_0021f8a0(void *object1);
u32 core_thunks_0021f97c(void);
void core_accessors_0021fa1c(GtCoreU32_14 *self, u32 a1, u32 a2, u32 a3);
u32 core_accessors_0021fa2c(GtCoreU32_14 *self, u32 a1, u32 a2, u32 a3);
void core_accessors_0021fa34(GtCoreU32_14 *self, u32 a1, u32 a2, u32 a3);
void core_accessors_0021fba0(GtCoreU32_14 *self, u32 a1, u32 a2, u32 a3);
void core_accessors_00221054(GtCoreU32_14 *self, u32 a1, u32 a2, u32 a3);
u32 core_factories_00221208(void *out);
u32 core_factories_00221258(GtCoreHolder *out);
u32 core_trivial_00226110(void);
u32 core_thunks_0022614c(void);
u32 core_thunks_00226218(void *object1, void *object2);
u32 core_factories_00226420(void *out);
u32 core_factories_00226470(GtCoreHolder *out);
u32 core_forwarders_002264b0(GtCoreVtObject *self, u32 a1, u32 a2, u32 a3);
u32 core_trivial_00229108(void);
u32 core_thunks_00229114(void);
u32 core_accessors_002291b8(GtCoreU32_14 *self);
u32 core_factories_00229a98(void *out);
u32 core_factories_00229ae8(GtCoreHolder *out);
u32 core_trivial_00229da0(void);
u32 core_thunks_00229dac(void);
u32 core_trivial_0022d5f0(void);
u32 core_thunks_0022d5fc(void);
u32 core_factories_0022d908(void *out);
u32 core_factories_0022da88(GtCoreHolder *out);
u32 core_trivial_0022dcbc(void);
u32 core_thunks_0022dcc8(void);
const void * core_constructors_0022dd30(GtCoreVtObject *self, u32 a1, u32 a2, u32 a3);
void core_trivial_0022dd60(void);
u32 core_factories_0022e224(GtCoreHolder *out);
u32 core_trivial_0022e264(void);
u32 core_thunks_0022e270(void);
u32 core_factories_0022ea94(void *out);
u32 core_factories_0022eae4(GtCoreHolder *out);
u32 core_trivial_0022f09c(void);
u32 core_thunks_0022f0d8(void);
u32 core_factories_0022f7a8(void *out);
u32 core_trivial_00230088(void);
u32 core_thunks_002300c4(void);
void core_leaves_002300cc(GtCoreU32_1c *self, u32 value);
void core_leaves_002300d4(GtCoreU32_20 *self, u32 value);
u32 core_trivial_00230d34(void);
u32 core_thunks_00230d40(void);
u32 core_factories_00232cec(GtCoreHolder *out);
u32 core_trivial_00232d2c(void);
u32 core_thunks_00232d38(void);
u32 core_factories_002330ac(void *out);
u32 core_factories_002330fc(GtCoreHolder *out);
u32 core_destructors_002331d8(GtCoreVtObject *self);
u32 core_trivial_002335f0(void);
u32 core_thunks_0023362c(void);
u32 core_factories_00233c2c(void *out);
u32 core_factories_00233c7c(GtCoreHolder *out);
u32 core_trivial_00233d0c(void);
u32 core_thunks_00233d18(void);
u32 core_trivial_00234a2c(void);
u32 core_thunks_00234a38(void);
u32 core_thunks_00235198(void *object1, void *object2);
u32 core_factories_0023543c(void *out);
u32 core_factories_0023548c(GtCoreHolder *out);
u32 core_trivial_002358b0(void);
u32 core_thunks_002358bc(void);
u32 core_thunks_002359c0(void *object1, void *object2);
u32 core_factories_00235d1c(void *out);
u32 core_factories_00235d6c(GtCoreHolder *out);
u32 core_destructors_00235de4(GtCoreVtObject *self);
u32 core_trivial_002362cc(void);
u32 core_thunks_002362d8(void);
u32 core_accessors_00236310(GtCoreU32_1c *self);
u32 core_leaves_00236318(GtCoreU8_24 *self);
float core_leaves_00236320(GtCoreF32_20 *self);
u32 core_leaves_00236328(GtCoreU8_2c *self);
void core_leaves_00236338(GtCoreU8_24 *self, u32 value);
void core_leaves_00236340(GtCoreU32_1c *self, u32 value);
u32 core_thunks_0023690c(void *object1, void *object2);
u32 core_thunks_0023691c(void *object1, void *object2);
u32 core_factories_00236b20(void *out);
u32 core_factories_002371e0(GtCoreHolder *out);
u32 core_trivial_00238b38(void);
u32 core_thunks_00238b74(void);
u32 core_destructors_00239150(GtCoreVtObject *self);
u32 core_trivial_002396cc(void);
u32 core_thunks_002396d8(void);
void core_thunks_00239718(void *object1);
u32 core_factories_0023a66c(void *out);
u32 core_factories_0023a6bc(GtCoreHolder *out);
u32 core_trivial_0023a980(void);
u32 core_trivial_0023a98c(void);
u32 core_trivial_0023a998(void);
u32 core_trivial_0023a9a4(void);
u32 core_thunks_0023aa60(void);
u32 core_thunks_0023ab18(void);
u32 core_thunks_0023abd8(void);
u32 core_thunks_0023ad6c(void);
u32 core_factories_0023b848(void *out);
u32 core_factories_0023b8e8(void *out);
u32 core_factories_0023b988(void *out);
u32 core_factories_0023c244(void *out);
u32 core_factories_0023c294(GtCoreHolder *out);
u32 core_trivial_0023cad0(void);
u32 core_trivial_0023cadc(void);
u32 core_thunks_0023cae8(void);
u32 core_thunks_0023cb20(void);
u32 core_thunks_0023cc14(void *object1, void *object2);
u32 core_thunks_0023cc24(void *object1, void *object2);
u32 core_thunks_0023cc34(void *object1, void *object2);
u32 core_thunks_0023cc44(void *object1, void *object2);
u32 core_factories_0023d0c8(void *out);
u32 core_factories_0023d48c(GtCoreHolder *out);
u32 core_factories_0023f1f8(void *out);
u32 core_factories_0023f248(GtCoreHolder *out);
u32 core_trivial_0023fc90(void);
u32 core_thunks_0023fc9c(void);
u32 core_refcount_00257930(GtCoreRefObject *self);
u32 core_refcount_00257970(GtCoreRefObject *self);
u32 core_refcount_002579ec(GtCoreHolder *holder);
u32 core_refcount_00257a08(GtCoreRefObject *self);
u32 core_refcount_00257a28(GtCoreRefObject *self);
u32 core_refcount_00257a78(GtCoreHolder *to, const GtCoreHolder *from);
u32 core_refcount_00257ab8(GtCoreHolder *to, const GtCoreHolder *from);
u32 core_refcount_00257ad8(GtCoreHolder *holder, void *object);
#endif
