#ifndef R6_SCENE_H
#define R6_SCENE_H

#include "../include/gt_types.h"

/* Objects of the 0x2cc7b8..0x2d0fff scene/transform band.  Field offsets are the
 * guest 32-bit offsets; sizes are checked on the 32-bit PSP target where pointer
 * fields have guest width. */

typedef struct R6SceneObj {
    u32 vtbl_00;                 /* +0x000 */
    u8 pad_004[0x244];           /* +0x004 */
    u8 sub_248[0x118];           /* +0x248 */
    u32 field_360;               /* +0x360 */
    u32 field_364;               /* +0x364 */
    u8 sub_368[0x40];            /* +0x368 */
} R6SceneObj;

/* 0x2ccfac: an eight-word state block (0,0,1,0,1,1,1,1). */
typedef struct R6SceneState8 {
    u32 field_00;
    u32 field_04;
    float field_08;
    u32 field_0c;
    float field_10;
    float field_14;
    float field_18;
    float field_1c;
} R6SceneState8;

/* 0x2cd098: four 12-byte blocks at 0x40/0x4c/0x58/0x64 plus tail fields. */
typedef struct R6SceneNodeState {
    u8 pad_000[0x40];
    u32 field_40;
    u32 field_44;
    u32 field_48;
    u32 field_4c;
    u32 field_50;
    float field_54;
    u32 field_58;
    float field_5c;
    u32 field_60;
    u32 field_64;
    u32 field_68;
    u32 field_6c;
    u32 field_70;
    float field_74;
    u8 field_78;
    u8 field_79;
} R6SceneNodeState;

/* 0x2cd1c4: two floats, the value at +4 clamped to the one at +0x18. */
typedef struct R6SceneFloatPair {
    u8 pad_000[4];
    float field_04;
    u8 pad_008[0x10];
    float field_18;
} R6SceneFloatPair;

/* 0x2cdd20: owner holding a pointer to a float at +0x29c. */
typedef struct R6SceneOwner {
    u8 pad_000[0x29c];
    GT_PTR32(float) field_29c;
} R6SceneOwner;

/* 0x2ce3e4: object carrying the two height-scale floats. */
typedef struct R6SceneScale {
    u8 pad_000[0x258];
    float field_258;
    float field_25c;
} R6SceneScale;

/* 0x2cf7f8: table pointer at +0x24. */
typedef struct R6SceneWordTable {
    u8 pad_000[0x24];
    GT_PTR32(u32) table;
} R6SceneWordTable;

/* 0x2cf93c: record table (+0x10 count, +0x14 base, 0x30-byte records). */
typedef struct R6SceneRecordTable {
    u8 pad_000[0x10];
    u32 count;
    GT_PTR32(u8) records;
} R6SceneRecordTable;

/* 0x2cf9e4: word table (+0x18 count, +0x1c words). */
typedef struct R6ScenePointerTable {
    u8 pad_000[0x18];
    u32 count;
    GT_PTR32(u32) words;
} R6ScenePointerTable;

/* 0x2cfcdc / 0x2cfcfc: relocatable pointer words. */
typedef struct R6SceneWord1 {
    u32 word_00;
} R6SceneWord1;

typedef struct R6SceneWord8 {
    u32 word_00;
    u32 word_04;
    u32 word_08;
    u32 word_0c;
    u32 word_10;
    u32 word_14;
    u32 word_18;
    u32 word_1c;
} R6SceneWord8;

/* 0x2d001c: callback/state record. */
typedef struct R6SceneCallback {
    u8 pad_000[4];
    u8 field_04;               /* +0x004 */
    u8 field_05;               /* +0x005 */
    u16 field_06;              /* +0x006 */
    u32 field_08;              /* +0x008 */
    u32 field_0c;              /* +0x00c */
    u32 field_10;              /* +0x010 */
    u32 field_14;              /* +0x014 */
    u32 field_18;              /* +0x018 */
    u32 field_1c;              /* +0x01c */
} R6SceneCallback;

/* 0x2d008c: object whose first word is its vtable. */
typedef struct R6SceneVtblObj {
    GT_PTR32(const void) vtbl;
} R6SceneVtblObj;

/* 0x2d1590 init variant A. */
typedef struct R6SceneInitA {
    GT_PTR32(const void) vtbl;
    u32 field_04;
    u32 field_08;
    u8 field_0c;
    u8 pad_00d[3];
    u32 field_10;
} R6SceneInitA;

/* 0x2d15ec init variant B. */
typedef struct R6SceneInitB {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0c;
    u32 field_10;
    u32 field_14;
    float field_18;
    float field_1c;
    float field_20;
    u32 field_24;
} R6SceneInitB;

/* 0x2d1ebc: two adjacent words. */
typedef struct R6ScenePair {
    u32 field_00;
    u32 field_04;
} R6ScenePair;

/* 0x2d3314 init variant C. */
typedef struct R6SceneInitC {
    float field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0c;
    u32 field_10;
} R6SceneInitC;

/* 0x2d3ca0 init variant D. */
typedef struct R6SceneInitD {
    u8 pad_000[4];
    u8 field_04;
    u8 field_05;
    u8 pad_006[2];
    float field_08;
    u32 field_0c;
} R6SceneInitD;

/* 0x2d5c18/0x2d5cd4 selector tables (types mapped to per-entry strides). */
typedef struct R6SceneU16_6 {
    u8 b00;
    u8 b01;
    u8 b02;
    u8 b03;
    u8 b04;
    u8 b05;
} R6SceneU16_6;

/* 0x2d92ac: five cleared words. */
typedef struct R6SceneFiveWords {
    u32 word_00;
    u32 word_04;
    u32 word_08;
    u32 word_0c;
    u32 word_10;
} R6SceneFiveWords;

/* 0x2e25fc: six-byte initial state. */
typedef struct R6SceneByteState {
    u8 byte_00;
    u8 byte_01;
    u8 byte_02;
    u8 byte_03;
    u8 byte_04;
    u8 byte_05;
} R6SceneByteState;

/* 0x2e2920 / 0x2e29a0: halfword value table with two bitmask slots. */
typedef struct R6SceneTagTable {
    u16 changed_mask;
    u16 set_mask;
    u16 data[35];
} R6SceneTagTable;

/* 0x2e5e94 / 0x2e5eb8 / 0x2e5efc: 0x38-byte entry in the table held at 0x0053ca3c. */
typedef struct R6SceneIndexEntry {
    u8 pad_000[4];
    s8 field_04;
    u8 pad_005[0x0b];
    u32 field_10;
    u32 field_14;
    u32 field_18;
    u32 field_1c;
    u8 pad_020[8];
    u32 field_28;
    u32 field_2c;
    u32 field_30;
    u32 field_34;
} R6SceneIndexEntry;

/* 0x2e8ebc / 0x2e8fa4 / 0x2e8fd4 / 0x2e8fe4: object with ring counters and buffer. */
typedef struct R6SceneRing {
    u8 pad_000[0x2094];
    s32 field_2094;
    s32 field_2098;
    s32 field_209c;
    u8 buffer_20a0[];
} R6SceneRing;

/* 0x2e0120: object with the float multiplier at +0x50. */
typedef struct R6SceneScaler {
    u8 pad_000[0x50];
    float field_50;
} R6SceneScaler;

/* 0x2e0a7c: object with the tag byte at +0x0b. */
typedef struct R6SceneTagObj {
    u32 field_00;
    u8 pad_004[7];
    u8 field_0b;
} R6SceneTagObj;

/* 0x2ed248..0x2ed308: inner state reached through outer->field_04. */
typedef struct R6SceneInner {
    u8 pad_000[0x2b0];
    u32 field_2b0;
    u32 field_2b4;
    u32 field_2b8;
    u32 field_2bc;
    u8 pad_2c0[0x50];
    u8 field_310;
    u8 field_311;
    u8 field_312;
    u8 field_313;
    float field_314;
    float field_318;
    float field_31c;
} R6SceneInner;

typedef struct R6SceneOuter {
    u8 pad_000[4];
    GT_PTR32(R6SceneInner) field_04;
} R6SceneOuter;

/* 0x2ee6c0..0x2eeb64: holder whose first word points at a referenced object. */
typedef struct R6SceneRefTarget {
    u32 field_00;
    u32 field_04;
    u8 pad_008[0x2c];
    u32 field_34;
    u8 pad_038[0x14];
    u8 field_4c;
    u8 pad_04d[3];
    float field_50;
    u8 pad_054;
    u8 field_55;
} R6SceneRefTarget;

typedef struct R6SceneRef {
    GT_PTR32(R6SceneRefTarget) target;
} R6SceneRef;

/* 0x2ef22c: four-float quad state written by quad_init. */
typedef struct R6SceneQuad {
    u8 pad_000[4];
    float field_04;
    float field_08;
    float field_0c;
    float field_10;
} R6SceneQuad;

/* 0x2f0054: object with word +4 cleared and value at +8. */
typedef struct R6ScenePair2 {
    u8 pad_000[4];
    u32 field_04;
    u32 field_08;
} R6ScenePair2;

/* 0x2eec0c: state object and its pointer holder/source. */
typedef struct R6SceneStateInner {
    u32 field_00;
    u32 field_04;
    GT_PTR32(void) field_08;
    u32 field_0c;
    u32 field_10;
    u32 field_14;
    float field_18;
    u32 field_1c;
    u32 field_20;
    u32 field_24;
    u8 pad_028[0x0c];
    u32 field_34;
    u32 field_38;
    u32 field_3c;
    u8 pad_040[0x0c];
    u8 field_4c;
    u8 pad_04d[8];
    u8 field_55;
    float field_58;
    float field_5c;
    float field_60;
    u8 pad_064[0x40];
    u32 field_a4;
} R6SceneStateInner;

typedef struct R6SceneStateSrc {
    u8 pad_000[8];
    u32 field_08;
    u32 field_0c;
} R6SceneStateSrc;

typedef struct R6SceneStateSlot {
    GT_PTR32(R6SceneStateInner) inner;
} R6SceneStateSlot;

/* 0x2f02fc..0x2f09d0: float-vector storage object. */
typedef struct R6SceneVecObj {
    u8 pad_000[4];
    float field_04;
    float field_08;
    float field_0c;
    float field_10;
    float field_14;
    float field_18;
    float field_1c;
    float field_20;
    float field_24;
    float field_28;
    float field_2c;
    float field_30;
    float field_34;
    float field_38;
} R6SceneVecObj;

/* 0x2f0b0c: two-float object. */
typedef struct R6SceneRatioElem {
    float field_00;
    u8 pad_004[0x10];
    float field_14;
} R6SceneRatioElem;

/* 0x2f0e9c / 0x2f0f24: object with flag bytes from +0x424. */
typedef struct R6SceneBits {
    u8 pad_000[0x424];
    u8 bits[1];
} R6SceneBits;

/* 0x2f2e90: object with u16 pointer at +0x30. */
typedef struct R6SceneSizeObj {
    u8 pad_000[0x30];
    GT_PTR32(u16) field_30;
} R6SceneSizeObj;

/* 0x2f30b4: object with signed halfword at +0x14. */
typedef struct R6SceneHalfObj {
    u8 pad_000[0x14];
    u16 field_14;
} R6SceneHalfObj;

/* 0x2f3fec: object with signed halfword at +0x0e. */
typedef struct R6SceneStatusHalf {
    u8 pad_000[0x0e];
    s16 field_0e;
} R6SceneStatusHalf;

/* 0x2f3ff8 / 0x2f40a8: split table frame and copy structs. */
typedef struct R6SceneListSrc {
    u8 pad_000[0x1e];
    u16 field_1e;
    u16 field_20;
} R6SceneListSrc;

typedef struct R6SceneListFrame {
    GT_PTR32(const R6SceneListSrc) field_00;
    u32 field_04;
    u32 field_08;
    GT_PTR32(u8) field_0c;
    GT_PTR32(u8) field_10;
    GT_PTR32(u8) field_14;
} R6SceneListFrame;

typedef struct R6SceneCopySrc {
    u8 pad_000[0x0c];
    u32 field_0c;
    u32 field_10;
} R6SceneCopySrc;

typedef struct R6SceneCopyDst {
    u32 pad_000;
    u32 field_04;
    u32 field_08;
} R6SceneCopyDst;

/* 0x2f3c8c: 16-byte split descriptors at 0x005431c4. */
typedef struct R6SceneSplitEntry {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0c;
} R6SceneSplitEntry;


typedef struct R6SceneArgsObj {
    u8 pad_000[0x10];
    u32 field_10;
    u32 field_14;
    u32 field_18;
    u32 field_1c;
} R6SceneArgsObj;

typedef struct R6SceneTaskSrc {
    u8 pad_000[4];
    s32 field_04;
    s32 field_08;
} R6SceneTaskSrc;

typedef struct R6SceneTaskOut {
    GT_PTR32(u8) field_00;
    u32 field_04;
    u32 field_08;
    float field_0c;
    float field_10;
} R6SceneTaskOut;

typedef struct R6SceneInitF {
    GT_PTR32(const void) vtbl;
    u32 field_04;
    u32 field_08;
    u32 field_0c;
    u32 field_10;
    u32 field_14;
    u32 field_18;
    u32 field_1c;
    u32 field_20;
    float field_24;
} R6SceneInitF;

typedef struct R6SceneVec3F {
    float field_00;
    float field_04;
    float field_08;
} R6SceneVec3F;

typedef struct R6SceneLinkSrc {
    u8 pad_000[4];
    u32 field_04;
    u32 field_08;
    u8 pad_00c[4];
    u32 field_10;
    u32 field_14;
    u32 field_18;
    u32 field_1c;
} R6SceneLinkSrc;

typedef struct R6SceneLinkDst {
    GT_PTR32(const R6SceneLinkSrc) field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0c;
    u32 field_10;
    u32 field_14;
    u32 field_18;
} R6SceneLinkDst;

typedef struct R6SceneStrideTable {
    u32 field_00;
    u16 field_04;
    u16 pad_006;
} R6SceneStrideTable;

typedef struct R6SceneTimeObj {
    u8 pad_000[0x6c];
    s16 field_6c;
    s16 field_6e;
    u32 field_70;
    GT_PTR32(GT_PTR32(const u8) const) field_74;
} R6SceneTimeObj;

typedef struct R6SceneTimeDst {
    u8 pad_000[0x52];
    u16 field_52;
} R6SceneTimeDst;

typedef struct R6SceneC4Target {
    u8 pad_000[0xc4];
    u8 field_c4;
} R6SceneC4Target;

typedef struct R6SceneC4Ref {
    GT_PTR32(R6SceneC4Target) target;
} R6SceneC4Ref;

typedef struct R6SceneArrayTarget {
    u32 base;
} R6SceneArrayTarget;

typedef struct R6SceneArrayRef {
    GT_PTR32(R6SceneArrayTarget) target;
} R6SceneArrayRef;

typedef struct R6SceneInitE {
    u32 field_00;
    float field_04;
    u32 field_08;
    u32 field_0c;
    u32 field_10;
    u32 field_14;
    u32 field_18;
    u32 field_1c;
} R6SceneInitE;

typedef struct R6SceneZeroEntry {
    u32 word_00;
    u32 word_04;
    u32 word_08;
    u32 word_0c;
    u32 word_10;
    u32 word_14;
} R6SceneZeroEntry;

typedef struct R6ScenePool {
    u8 pad_000[0x0c];
    GT_PTR32(R6SceneZeroEntry) field_0c;
    u8 pad_010[0x14];
    GT_PTR32(u16) field_24;
    u8 pad_028[0x0c];
    u32 field_34;
} R6ScenePool;

typedef struct R6SceneNode {
    u8 pad_000[0xe4];
    s16 field_e4;
} R6SceneNode;

typedef struct R6SceneThing {
    u32 field_00;
    u32 field_04;
    u8 field_08;
    u8 field_09;
    u8 pad_00a[0x2f];
    s8 field_39;
    u8 pad_03a[2];
    s16 field_3c;
    u8 pad_03e[0x16a];
    u32 field_1a8;
} R6SceneThing;

typedef struct R6SceneThingRef {
    GT_PTR32(R6SceneThing) obj;
} R6SceneThingRef;

typedef struct R6SceneTagged40 {
    u8 pad_000[0x40];
    u32 field_40;
} R6SceneTagged40;

typedef struct R6SceneStepObj {
    u8 pad_000[0xe6];
    s16 field_e6;
} R6SceneStepObj;

typedef struct R6SceneSelRecord {
    u32 tag;
    s32 raw_speed;
    u32 pad_08;
    float limit;
} R6SceneSelRecord;

typedef struct R6SceneDynCache {
    u8 pad_000[0x80];
    GT_PTR32(const void) refresh;
    u8 field_84;
    u8 field_85;
    u8 pad_086[0x0a];
    u32 sel_data[0x13];          /* +0x90..+0xdc, 16-byte slots */
    float field_dc;
    float field_e0;
    u8 field_e4;
    u8 field_e5;
} R6SceneDynCache;

typedef struct R6SceneInitObj {
    GT_PTR32(const void) vtbl;            /* +0x00 */
    u32 field_04;
    u32 field_08;
    u32 field_0c;
    u32 field_10;
    u32 field_14;
    u32 field_18;
    u8 field_1c;
    u8 field_1d;
    u8 field_1e;
    u8 field_1f;
    u8 field_20;
    u8 field_21;
    u8 field_22;
    u8 field_23;
    u16 field_24;
    u16 field_26;
    u32 field_28;
    u32 field_2c;
    float field_30;
    u16 field_34;
    u16 pad_036;
    u32 field_38;
} R6SceneInitObj;

typedef struct R6SceneScaleEntry {
    s16 field_00;
    s16 field_02;
    s16 field_04;
    s16 field_06;
    u32 field_08;
    u32 pad_0c;
} R6SceneScaleEntry;

typedef struct R6SceneCurveSlot {
    u8 field_00;
    u8 field_01;
    u8 field_02;
    u8 field_03;
    u8 field_04;
    s8 field_05;
    u8 pad_06[2];
    float field_08;
    float field_0c;
} R6SceneCurveSlot;

typedef struct R6SceneCurveTable {
    u8 pad_000[4];
    R6SceneCurveSlot slot[2];    /* +0x04..+0x24 */
    GT_PTR32(R6SceneScaleEntry) entries;  /* +0x24 */
    u8 pad_028[4];
    u32 field_2c;
    u32 field_30;
    float field_34;
    float field_38;
    float field_3c;
    u32 field_40;
    u8 field_44;
    u8 pad_045[3];
} R6SceneCurveTable;

typedef struct R6SceneTenWords {
    u32 word[10];
} R6SceneTenWords;

typedef struct R6SceneFlagObj {
    GT_PTR32(const void) vtbl;
    u32 field_04;
    u32 field_08;
    u32 field_0c;
    u32 field_10;
    u8 field_14;
    u8 field_15;
    u8 field_16;
    u8 pad_017;
    u32 field_18;
    u32 field_1c;
} R6SceneFlagObj;

typedef struct R6SceneValue38 {
    u8 pad_000[0x38];
    u32 field_38;
} R6SceneValue38;

typedef struct R6SceneHolder8 {
    u8 pad_000[8];
    GT_PTR32(R6SceneValue38) field_08;
} R6SceneHolder8;

typedef struct R6SceneListMem {
    GT_PTR32(const void) vtbl;
    GT_PTR32(struct R6SceneListMem) next;
    GT_PTR32(struct R6SceneListMem) self;
} R6SceneListMem;

typedef struct R6SceneDNode {
    GT_PTR32(struct R6SceneDNode) next;
    GT_PTR32(struct R6SceneDNode) self;
    u32 field_08;
    u32 field_0c;
} R6SceneDNode;

typedef void (*GtFn_R6SceneCallbackObj_cb30)(u32, void *);
typedef void (*GtFn_R6SceneCallbackObj_cb48)(u32, void *);
typedef struct R6SceneCallbackObj {
    u8 pad_000[0x30];
    GT_FNPTR32(GtFn_R6SceneCallbackObj_cb30) cb30;
    u32 field_34;
    u8 pad_038[0x10];
    GT_FNPTR32(GtFn_R6SceneCallbackObj_cb48) cb48;
    u32 field_4c;
    u32 field_50;
} R6SceneCallbackObj;

typedef struct R6SceneStateBlock {
    u8 pad_000[0x34];
    u32 field_34;
    u32 field_38;
} R6SceneStateBlock;

typedef struct R6SceneSub54Obj {
    u8 pad_000[0x54];
    GT_PTR32(R6SceneStateBlock) field_54;
    u8 pad_058[0x14];
    GT_PTR32(const void) field_6c;
    u32 field_70;
    GT_PTR32(const void) field_74;
    u32 field_78;
    u8 pad_07c[0x7c];
    R6SceneStateBlock field_f8;
} R6SceneSub54Obj;

typedef struct R6SceneRecord24 {
    u32 word[6];
} R6SceneRecord24;

typedef struct R6SceneLinkNode4 {
    u32 field_00;
    GT_PTR32(struct R6SceneLinkNode4) next;
} R6SceneLinkNode4;

typedef struct R6SceneListNodeList {
    GT_PTR32(R6SceneLinkNode4) head;
    GT_PTR32(R6SceneLinkNode4) tail;
    u32 count;
} R6SceneListNodeList;

typedef struct R6SceneListOwner {
    u8 pad_000[0xc];
    R6SceneListNodeList list;
} R6SceneListOwner;

typedef struct R6SceneForwardNode {
    GT_PTR32(struct R6SceneForwardNode) next;
} R6SceneForwardNode;

typedef struct R6SceneForwardList {
    GT_PTR32(R6SceneForwardNode) head;
    GT_PTR32(R6SceneForwardNode) tail;
    u32 count;
} R6SceneForwardList;

typedef struct R6SceneBackList {
    GT_PTR32(R6SceneLinkNode4) head;
    GT_PTR32(R6SceneLinkNode4) tail;
    u32 count;
} R6SceneBackList;

typedef struct R6SceneTwoWords30 {
    u8 pad_000[0x30];
    u32 field_30;
    u32 field_34;
} R6SceneTwoWords30;

typedef struct R6ScenePointerTriple {
    u8 pad_000[0x80];
    u32 field_80;
    u32 field_84;
    u32 field_88;
    GT_PTR32(const void) field_8c;
} R6ScenePointerTriple;

typedef struct R6SceneTripleSrc {
    u32 word[3];
} R6SceneTripleSrc;

typedef struct R6SceneTriIndex {
    s32 cur;
    s32 skip;
    s32 prev;
} R6SceneTriIndex;

typedef struct R6SceneGetterObj {
    u8 pad_000[0x28];
    u32 field_28;
    u32 field_2c;
    u32 field_30;
    u8 pad_034[0x44];
    u32 field_78;
} R6SceneGetterObj;

typedef struct R6SceneCounterObj {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0c;
    u32 field_10;
    u32 field_14;
    u8 pad_018[0x28];
    u32 field_40;
    u32 field_44;
    u32 field_48;
    u32 field_4c;
} R6SceneCounterObj;

typedef struct R6SceneWords5 {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0c;
    u32 field_10;
} R6SceneWords5;

typedef struct R6SceneRec10 {
    u32 field_00;
    u32 field_04;
    u8 field_08;
    u8 pad_009[3];
    u32 field_0c;
} R6SceneRec10;

typedef struct R6SceneRec10D {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    u8 field_0c;
    u8 field_0d;
    u8 pad_00e[2];
} R6SceneRec10D;

typedef struct R6SceneListMemX {
    GT_PTR32(const void) vtbl;
    GT_PTR32(struct R6SceneListMemX) next;
    GT_PTR32(struct R6SceneListMemX) self;
    u32 field_0c;
} R6SceneListMemX;

typedef struct R6SceneItem16 {
    u32 word[4];
} R6SceneItem16;

typedef struct R6SceneEntryU64 {
    u8 pad_000[8];
    u32 field_08;
    u32 field_0c;
} R6SceneEntryU64;

typedef struct R6SceneTableObj {
    u8 pad_000[0x2c];
    GT_PTR32(R6SceneEntryU64) table;
    u32 pad_030;
    u32 count;
} R6SceneTableObj;

typedef struct R6SceneNode4 {
    u32 field_00;
    u32 field_04;
    GT_PTR32(struct R6SceneNode4) next;
    GT_PTR32(struct R6SceneNode4) self;
} R6SceneNode4;

typedef struct R6SceneNode5 {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0c;
    u32 field_10;
    GT_PTR32(struct R6SceneNode5) next;
} R6SceneNode5;

typedef struct R6SceneThreePtr {
    GT_PTR32(const void) ptr;
    u32 field_04;
    u32 field_08;
} R6SceneThreePtr;

typedef struct R6SceneDListNode {
    u32 field_00;
    GT_PTR32(struct R6SceneDListNode) prev;
    GT_PTR32(struct R6SceneDListNode) next;
} R6SceneDListNode;

typedef struct R6SceneDList {
    u32 field_00;
    GT_PTR32(R6SceneDListNode) head;
    GT_PTR32(R6SceneDListNode) tail;
} R6SceneDList;

typedef struct R6ScenePickObj {
    u8 pad_000[0x218];
    GT_PTR32(R6SceneItem16) table;
} R6ScenePickObj;

typedef struct R6SceneClampObj {
    s32 value;
    s32 low;
    s32 high;
} R6SceneClampObj;

typedef struct R6SceneBitsetByte {
    u8 pad_000[4];
    u8 count;
    u8 bits[32];
} R6SceneBitsetByte;

typedef struct R6SceneInt16Table {
    u8 pad_000[2];
    u16 count;
    s16 entry[1];
} R6SceneInt16Table;

typedef struct R6SceneLengthRecord {
    u8 pad_000[4];
    u16 length;
} R6SceneLengthRecord;

typedef struct R6SceneObj5620 {
    GT_PTR32(const void) vtbl;
    u32 field_04;
    u32 field_08;
    u32 field_0c;
    u32 field_10;
    u32 field_14;
    u32 field_18;
} R6SceneObj5620;

typedef struct R6SceneCell {
    u8 pad_000[0xc4];
    u32 field_c4[4];
    u8 pad_0d4[0x48];
    u8 field_11c;
    u8 field_11d;
} R6SceneCell;

typedef struct R6SceneCellRef {
    GT_PTR32(R6SceneCell) obj;
} R6SceneCellRef;

typedef struct R6SceneSevenWords {
    u32 word_00;
    u32 word_04;
    u8 byte_08;
    u8 pad_009[3];
    u32 word_0c;
    u32 word_10;
    u32 word_14;
    u32 word_18;
} R6SceneSevenWords;

typedef struct R6SceneBswap {
    u32 word;
} R6SceneBswap;

typedef struct R6SceneObjA8 {
    u8 pad_000[0xa8];
    u32 field_a8;
} R6SceneObjA8;

typedef struct R6SceneRingBuf {
    GT_PTR32(const void) vtbl;
    u32 field_04;
    u32 field_08;
    s32 field_0c;
    GT_PTR32(u8) field_10;
    u32 field_14;
    u32 field_18;
    u32 field_1c;
    u16 field_20;
    u16 pad_022;
} R6SceneRingBuf;

typedef struct R6SceneObj5630 {
    GT_PTR32(const void) vtbl;
    u8 pad_004[0xc];
    u32 field_10;
    u8 pad_014[0x10];
    u32 field_24;
    u8 field_28;
    u8 pad_029[3];
} R6SceneObj5630;

typedef struct R6SceneRec16 {
    u32 field_00;
    u16 field_04;
    u16 field_06;
    u16 field_08;
    u16 field_0a;
    u16 field_0c;
    u16 field_0e;
} R6SceneRec16;

typedef struct R6SceneU16Writer {
    u8 pad_000[0x20];
    GT_PTR32(u16) base;
    GT_PTR32(u16) end;
    u32 count;
    GT_PTR32(u16) cursor;
} R6SceneU16Writer;

typedef struct R6SceneItemTable40 {
    u8 pad_000[0x40];
    GT_PTR32(R6SceneItem16) field_40;
    u32 pad_044;
    GT_PTR32(R6SceneItem16) field_48;
    u32 pad_04c;
    GT_PTR32(R6SceneItem16) field_50;
} R6SceneItemTable40;

typedef struct R6SceneOut34 {
    u8 pad_000[0x34];
    u32 field_34;
    u32 field_38;
    u16 field_3c;
    u16 field_3e;
} R6SceneOut34;

typedef struct R6SceneByteSink {
    u8 pad_000[0x38];
    GT_PTR32(u8) cursor;
} R6SceneByteSink;

typedef struct R6SceneRegionObj {
    u8 pad_000[0x14];
    GT_PTR32(const u8) field_14;
    u8 pad_018[0x1c];
    GT_PTR32(const u8) field_34;
    u8 pad_038[8];
    GT_PTR32(const u8) field_40;
    u8 pad_044[4];
    GT_PTR32(const u8) field_48;
    u8 pad_04c[4];
    GT_PTR32(const u8) field_50;
} R6SceneRegionObj;

typedef struct R6SceneTwoWords20 {
    u8 pad_000[0x20];
    u32 field_20;
    u32 field_24;
} R6SceneTwoWords20;

typedef struct R6SceneSubObj {
    u8 pad_000[0x3c];
    s32 field_3c;
    u32 pad_040;
    s32 field_44;
} R6SceneSubObj;

typedef struct R6SceneObj54 {
    u8 pad_000[0x2c];
    u32 field_2c;
    u32 field_30;
    u8 pad_034[0x20];
    u32 field_54;
} R6SceneObj54;

typedef struct R6SceneObj14 {
    u8 pad_000[0x0c];
    u32 field_0c;
    u32 field_10;
    u32 field_14;
} R6SceneObj14;

typedef struct R6SceneByteObj {
    u8 pad_000[1];
    u8 field_01;
    u8 pad_002[2];
} R6SceneByteObj;

typedef struct R6SceneU16Pair {
    u8 pad_000[4];
    u16 field_04;
    u16 field_06;
} R6SceneU16Pair;

typedef struct R6SceneU16Swap {
    u8 pad_000[2];
    u16 field_02;
} R6SceneU16Swap;

typedef struct R6SceneRecAE {
    u32 field_00;
    u8 field_04;
    u8 pad_005[3];
    u32 field_08;
    u32 field_0c;
    u32 field_10;
} R6SceneRecAE;

typedef struct R6SceneCheckParts {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0c;
} R6SceneCheckParts;

typedef struct R6SceneObj66f0 {
    GT_PTR32(const void) vtbl;
    u32 field_04;
    u32 field_08;
    u32 field_0c;
    u32 field_10;
    u32 field_14;
    u32 field_18;
} R6SceneObj66f0;

typedef struct R6SceneObjA714 {
    u32 field_00;
    u32 field_04;
    u8 field_08;
    u8 field_09;
    u8 pad_00a[2];
    u32 field_0c;
    u32 field_10;
    u32 field_14;
} R6SceneObjA714;

typedef struct R6SceneTwoWords60 {
    u8 pad_000[0x60];
    u32 field_60;
} R6SceneTwoWords60;

typedef struct R6SceneBig8f8 {
    u8 pad_000[0x8f8];
    s32 field_8f8;
} R6SceneBig8f8;

typedef struct R6SceneFourWords {
    GT_PTR32(const void) vtbl;
    u32 field_04;
    u32 field_08;
    u32 field_0c;
} R6SceneFourWords;

typedef struct R6SceneClearBlock {
    u8 pad_000[0xd4];
    u32 field_d4;
    u32 field_d8;
    u32 field_dc;
    u32 field_e0;
    u32 field_e4;
    u32 field_e8;
    u32 field_ec;
    u32 field_f0;
    u32 field_f4;
    u32 field_f8;
    u32 field_fc;
} R6SceneClearBlock;


/* 0x32b44c: large object with two sentinel words at +0x9638. */
typedef struct R6SceneBigObj9638 {
    u8 pad_000[0x9638];
    u32 field_9638;
    u32 field_963c;
} R6SceneBigObj9638;

/* 0x305538: callback object with context word at +0x1c. */
typedef struct R6SceneTailCbObj {
    u8 pad_000[0x1c];
    u32 field_1c;
} R6SceneTailCbObj;

/* 0x323874: cursor object (+0x74 base, +0x7c limit, +0x90 flag). */
typedef struct R6SceneCursor {
    u8 pad_000[0x74];
    u32 field_74;
    u32 field_78;
    u32 field_7c;
    u32 field_80;
    u8 field_84;
    u8 pad_085[0xb];
    u8 field_90;
} R6SceneCursor;

/* 0x326908 / 0x326934: bitset stored as 32-bit words at +4. */
typedef struct R6SceneBitsetWords {
    u8 pad_000[4];
    GT_PTR32(u32) words;
} R6SceneBitsetWords;

/* 0x3277d8 / 0x327800: singly linked free list with counters at +0x14/+0x18. */
typedef struct R6SceneFreeNode {
    GT_PTR32(struct R6SceneFreeNode) next;
} R6SceneFreeNode;

typedef struct R6SceneFreeList {
    u8 pad_000[0x10];
    GT_PTR32(R6SceneFreeNode) head;
    s32 used;
    s32 free;
} R6SceneFreeList;

/* 0x32842c..0x328458: allocator link nodes and arena bounds. */
typedef struct R6SceneArenaNode {
    GT_PTR32(struct R6SceneArenaNode) prev;
    GT_PTR32(struct R6SceneArenaNode) next;
} R6SceneArenaNode;

typedef struct R6SceneArena {
    u32 field_00;
    GT_PTR32(R6SceneArenaNode) field_04;
    GT_PTR32(R6SceneArenaNode) limit;
    GT_PTR32(R6SceneArenaNode) field_0c;
} R6SceneArena;

/* 0x3284a4: size-class index helper. */
/* 0x328780: four-word chunk candidate and its descriptor bounds at +4/+8. */
typedef struct R6SceneChunkCandidate {
    u32 word_00;
    u32 word_04;
    u32 word_08;
    u32 word_0c;
} R6SceneChunkCandidate;

typedef struct R6SceneChunkDesc {
    u32 pad_000;
    GT_PTR32(const R6SceneChunkCandidate) lower;
    GT_PTR32(const R6SceneChunkCandidate) upper;
} R6SceneChunkDesc;

/* 0x327ee0: arena chunk header (size/flags word, payload word). */
typedef struct R6SceneChunk {
    u32 size_flags;
    u32 field_04;
} R6SceneChunk;

/* 0x3232d4: slot pool (+0x10 tags, +0x14 heads, +0x18 slot entries). */
typedef struct R6SceneValueSlot {
    s16 field_00;
    s16 field_02;
} R6SceneValueSlot;

typedef struct R6SceneSlotPool {
    u8 pad_000[0x10];
    GT_PTR32(u8) tags;
    GT_PTR32(s16) heads;
    GT_PTR32(R6SceneValueSlot) slots;
    u16 field_1c;
    u16 field_1e;
} R6SceneSlotPool;

/* 0x323e00: row kind source (+4) and two-byte header. */
typedef struct R6SceneRowKind {
    u8 pad_000[4];
    s32 field_04;
} R6SceneRowKind;

typedef struct R6SceneRowHeader {
    u8 field_00;
    u8 field_01;
} R6SceneRowHeader;

/* 0x3246bc / 0x324704: tag record writers. */
typedef struct R6SceneTagSource {
    u8 pad_000[0x6c];
    u32 field_6c;
} R6SceneTagSource;

typedef struct R6SceneTag8 {
    u8 bytes[8];
} R6SceneTag8;

typedef struct R6SceneTagKind {
    u8 pad_000[4];
    s32 field_04;
} R6SceneTagKind;

typedef struct R6SceneTag10 {
    u8 bytes[10];
} R6SceneTag10;

/* 0x322b28: byte-stream reader state. */
typedef struct R6SceneByteReader {
    u8 pad_000[4];
    u32 field_04;
    GT_PTR32(const u16) field_08;
    GT_PTR32(const u8) field_0c;
    u8 pad_010[0x10];
    s16 field_20;
} R6SceneByteReader;

/* 0x33637c: PRNG state word. */
typedef struct R6SceneRng {
    u32 state;
} R6SceneRng;

/* 0x336410: aligned span. */
typedef struct R6SceneRange {
    u32 offset;
    u32 length;
} R6SceneRange;

/* 0x33aa88: level table (inline entries at +0x320, count at +0x644). */
typedef struct R6SceneRateEntry {
    u32 lo;
    u32 hi;
} R6SceneRateEntry;

typedef struct R6SceneRateTable {
    u8 pad_000[0x320];
    R6SceneRateEntry entries[100];
    u8 pad_640[4];
    s32 field_644;
} R6SceneRateTable;

/* 0x33cb48: halfword table at +0x948. */
typedef struct R6SceneHalfTable {
    u8 pad_000[0x948];
    s16 table[32];
} R6SceneHalfTable;

/* 0x334c78 / 0x335484 / 0x335548: reference-counted object constructors. */
typedef struct R6SceneRefObject {
    u32 field_00;
    u32 refcount;
} R6SceneRefObject;

typedef struct R6SceneRefSource {
    u32 field_00;
    GT_PTR32(R6SceneRefObject) object;
} R6SceneRefSource;

typedef struct R6SceneVtblObj40 {
    GT_PTR32(const void) vtbl_00;
    u32 field_04;
    u16 field_08;
    u16 field_0a;
    GT_PTR32(const void) field_0c;
    GT_PTR32(R6SceneRefObject) field_10;
    GT_PTR32(const void) field_14;
    GT_PTR32(R6SceneRefObject) field_18;
    GT_PTR32(const void) field_1c;
    GT_PTR32(R6SceneRefObject) field_20;
} R6SceneVtblObj40;

/* 0x33a744: copy record with two untouched bytes at +0xa. */
typedef struct R6SceneFieldRecord {
    u32 field_00;
    u32 field_04;
    u8 field_08;
    u8 field_09;
    u8 pad_0a[2];
    u32 field_0c;
    u32 field_10;
    u32 field_14;
} R6SceneFieldRecord;

/* 0x33b7cc / 0x33b838 / 0x33b8c0: 0x16-byte record and packed 6-byte tail. */
typedef struct R6SceneRec22 {
    u16 field_00;
    u16 field_02;
    u16 field_04;
    u16 field_06;
    u16 field_08;
    u16 field_0a;
    u16 field_0c;
    u16 field_0e;
    u32 field_10;
    u8 field_14;
    u8 field_15;
} R6SceneRec22;

typedef struct R6ScenePacked6 {
    u8 bytes[6];
} R6ScenePacked6;

/* 0x33067c: ten-word record reset. */
typedef struct R6SceneRec28 {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0c;
    u32 field_10;
    u32 field_14;
    u32 field_18;
    u32 field_1c;
    u32 field_20;
    u32 field_24;
} R6SceneRec28;

/* 0x325070: classification threshold tables at 0x48fa00 and 0x48f940. */
typedef struct R6SceneClassLimitsA {
    u8 pad_000[0x14];
    u32 field_14;
    u32 field_18;
    u32 field_1c;
    u32 field_20;
    u32 field_24;
} R6SceneClassLimitsA;

typedef struct R6SceneClassLimitsB {
    u8 pad_000[0x50];
    u32 field_50;
    u32 field_54;
    u32 field_58;
    u32 field_5c;
    u32 field_60;
    u32 field_64;
    u32 field_68;
    u32 field_6c;
    u32 field_70;
    u32 field_74;
    u32 field_78;
    u32 field_7c;
    u32 field_80;
    u32 field_84;
    u32 field_88;
    u32 field_8c;
    u32 field_90;
    u32 field_94;
} R6SceneClassLimitsB;

extern u32 r6_scene_global_00543344;
typedef void (*R6SceneSelfCb)(void *);
extern GT_FNPTR32(R6SceneSelfCb) r6_scene_cb_00543348;
extern const u8 r6_scene_vtable_004d68e8[];
extern const u8 r6_scene_vtable_004d68f8[];
extern const u8 r6_scene_vtable_004d6908[];
extern const u8 r6_scene_vtable_004d6928[];
extern const R6SceneClassLimitsA r6_scene_limits_0048fa00;
extern const R6SceneClassLimitsB r6_scene_limits_0048f940;
#if __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(R6SceneObj) >= 0x3A8, "R6SceneObj size");
_Static_assert(__builtin_offsetof(R6SceneObj, field_360) == 0x360, "R6SceneObj field_360");
_Static_assert(__builtin_offsetof(R6SceneObj, sub_368) == 0x368, "R6SceneObj sub_368");
_Static_assert(sizeof(R6SceneNodeState) >= 0x7A, "R6SceneNodeState size");
_Static_assert(__builtin_offsetof(R6SceneNodeState, field_74) == 0x74, "node field_74");
_Static_assert(__builtin_offsetof(R6SceneFloatPair, field_18) == 0x18, "pair field_18");
_Static_assert(__builtin_offsetof(R6SceneOwner, field_29c) == 0x29c, "owner field_29c");
_Static_assert(sizeof(R6SceneScale) == 0x260, "scale size");
_Static_assert(__builtin_offsetof(R6SceneScale, field_258) == 0x258, "scale field_258");
_Static_assert(__builtin_offsetof(R6SceneWordTable, table) == 0x24, "word table");
_Static_assert(__builtin_offsetof(R6SceneRecordTable, count) == 0x10, "record count");
_Static_assert(__builtin_offsetof(R6SceneRecordTable, records) == 0x14, "record base");
_Static_assert(sizeof(R6ScenePointerTable) == 0x20, "pointer table size");
_Static_assert(__builtin_offsetof(R6ScenePointerTable, words) == 0x1c, "pointer table words");
_Static_assert(sizeof(R6SceneWord8) == 0x20, "word8 size");
_Static_assert(__builtin_offsetof(R6SceneCallback, field_1c) == 0x1c, "callback field_1c");
_Static_assert(sizeof(R6SceneCallback) == 0x20, "callback size");
_Static_assert(sizeof(R6SceneInitA) == 0x14, "init A size");
_Static_assert(sizeof(R6SceneInitB) == 0x28, "init B size");
_Static_assert(sizeof(R6SceneInitC) == 0x14, "init C size");
_Static_assert(sizeof(R6SceneInitD) == 0x10, "init D size");
_Static_assert(sizeof(R6SceneInner) >= 0x320, "inner size");
_Static_assert(__builtin_offsetof(R6SceneInner, field_2b0) == 0x2b0, "inner 2b0");
_Static_assert(__builtin_offsetof(R6SceneInner, field_314) == 0x314, "inner 314");
_Static_assert(__builtin_offsetof(R6SceneOuter, field_04) == 0x4, "outer 04");
_Static_assert(__builtin_offsetof(R6SceneRefTarget, field_4c) == 0x4c, "ref 4c");
_Static_assert(__builtin_offsetof(R6SceneRefTarget, field_50) == 0x50, "ref 50");
_Static_assert(__builtin_offsetof(R6SceneRefTarget, field_55) == 0x55, "ref 55");
_Static_assert(__builtin_offsetof(R6SceneQuad, field_10) == 0x10, "quad 10");
_Static_assert(sizeof(R6SceneQuad) == 0x14, "quad size");
_Static_assert(sizeof(R6ScenePair2) == 0xc, "pair2 size");
_Static_assert(__builtin_offsetof(R6SceneStateInner, field_08) == 0x8, "state inner 08");
_Static_assert(__builtin_offsetof(R6SceneStateInner, field_55) == 0x55, "state inner 55");
_Static_assert(__builtin_offsetof(R6SceneStateInner, field_60) == 0x60, "state inner 60");
_Static_assert(__builtin_offsetof(R6SceneStateInner, field_a4) == 0xa4, "state inner a4");
_Static_assert(__builtin_offsetof(R6SceneStateSrc, field_08) == 0x8, "state src 08");

_Static_assert(sizeof(R6SceneU16_6) == 6, "u16_6 size");
_Static_assert(sizeof(R6SceneFiveWords) == 0x14, "five words size");
_Static_assert(sizeof(R6SceneByteState) == 6, "byte state size");
_Static_assert(sizeof(R6SceneTagTable) == 0x4A, "tag table size");
_Static_assert(sizeof(R6SceneIndexEntry) == 0x38, "index entry size");
_Static_assert(__builtin_offsetof(R6SceneIndexEntry, field_10) == 0x10, "index entry field_10");
_Static_assert(__builtin_offsetof(R6SceneIndexEntry, field_28) == 0x28, "index entry field_28");
_Static_assert(__builtin_offsetof(R6SceneIndexEntry, field_34) == 0x34, "index entry field_34");
_Static_assert(__builtin_offsetof(R6SceneRing, field_2094) == 0x2094, "ring field_2094");
_Static_assert(__builtin_offsetof(R6SceneRing, field_209c) == 0x209c, "ring field_209c");
_Static_assert(sizeof(R6SceneScaler) == 0x54, "scaler size");
_Static_assert(__builtin_offsetof(R6SceneTagObj, field_0b) == 0x0b, "tag offset");
_Static_assert(sizeof(R6SceneVecObj) == 0x3c, "vec obj size");
_Static_assert(__builtin_offsetof(R6SceneVecObj, field_38) == 0x38, "vec obj 38");
_Static_assert(sizeof(R6SceneRatioElem) == 0x18, "ratio elem size");
_Static_assert(__builtin_offsetof(R6SceneRatioElem, field_14) == 0x14, "ratio elem 14");
_Static_assert(__builtin_offsetof(R6SceneBits, bits) == 0x424, "bits offset");
_Static_assert(__builtin_offsetof(R6SceneSizeObj, field_30) == 0x30, "size obj 30");
_Static_assert(sizeof(R6SceneHalfObj) == 0x16, "half obj size");
_Static_assert(sizeof(R6SceneArgsObj) == 0x20, "args obj size");
_Static_assert(sizeof(R6SceneTaskSrc) == 0xc, "task src size");
_Static_assert(sizeof(R6SceneTaskOut) == 0x14, "task out size");
_Static_assert(__builtin_offsetof(R6SceneTaskOut, field_10) == 0x10, "task out 10");
_Static_assert(sizeof(R6SceneInitF) == 0x28, "init F size");
_Static_assert(__builtin_offsetof(R6SceneInitF, field_24) == 0x24, "init F 24");
_Static_assert(sizeof(R6SceneVec3F) == 0xc, "vec3f size");
_Static_assert(sizeof(R6SceneLinkSrc) == 0x20, "link src size");
_Static_assert(sizeof(R6SceneLinkDst) == 0x1c, "link dst size");
_Static_assert(__builtin_offsetof(R6SceneStrideTable, field_04) == 0x4, "stride 4");
_Static_assert(__builtin_offsetof(R6SceneTimeObj, field_6c) == 0x6c, "time 6c");
_Static_assert(__builtin_offsetof(R6SceneTimeObj, field_70) == 0x70, "time 70");
_Static_assert(__builtin_offsetof(R6SceneTimeObj, field_74) == 0x74, "time 74");
_Static_assert(__builtin_offsetof(R6SceneTimeDst, field_52) == 0x52, "time dst 52");
_Static_assert(__builtin_offsetof(R6SceneC4Target, field_c4) == 0xc4, "c4 target");
_Static_assert(sizeof(R6SceneInitE) == 0x20, "init E size");
_Static_assert(sizeof(R6SceneZeroEntry) == 0x18, "zero entry size");
_Static_assert(__builtin_offsetof(R6ScenePool, field_0c) == 0x0c, "pool 0c");
_Static_assert(__builtin_offsetof(R6ScenePool, field_24) == 0x24, "pool 24");
_Static_assert(__builtin_offsetof(R6ScenePool, field_34) == 0x34, "pool 34");
_Static_assert(__builtin_offsetof(R6SceneNode, field_e4) == 0xe4, "node e4");
_Static_assert(__builtin_offsetof(R6SceneThing, field_04) == 0x4, "thing 04");
_Static_assert(__builtin_offsetof(R6SceneThing, field_08) == 0x8, "thing 08");
_Static_assert(__builtin_offsetof(R6SceneThing, field_39) == 0x39, "thing 39");
_Static_assert(__builtin_offsetof(R6SceneThing, field_3c) == 0x3c, "thing 3c");
_Static_assert(__builtin_offsetof(R6SceneThing, field_1a8) == 0x1a8, "thing 1a8");
_Static_assert(__builtin_offsetof(R6SceneTagged40, field_40) == 0x40, "tagged 40");

_Static_assert(__builtin_offsetof(R6SceneStatusHalf, field_0e) == 0x0e, "status half 0e");
_Static_assert(__builtin_offsetof(R6SceneDynCache, refresh) == 0x80, "dyn refresh");
_Static_assert(__builtin_offsetof(R6SceneDynCache, sel_data) == 0x90, "dyn sel_data");
_Static_assert(__builtin_offsetof(R6SceneDynCache, field_dc) == 0xdc, "dyn dc");
_Static_assert(__builtin_offsetof(R6SceneDynCache, field_e0) == 0xe0, "dyn e0");
_Static_assert(__builtin_offsetof(R6SceneDynCache, field_e4) == 0xe4, "dyn e4");
_Static_assert(__builtin_offsetof(R6SceneDynCache, field_e5) == 0xe5, "dyn e5");
_Static_assert(__builtin_offsetof(R6SceneInitObj, field_18) == 0x18, "obj 18");
_Static_assert(__builtin_offsetof(R6SceneInitObj, field_1c) == 0x1c, "obj 1c");
_Static_assert(__builtin_offsetof(R6SceneInitObj, field_24) == 0x24, "obj 24");
_Static_assert(__builtin_offsetof(R6SceneInitObj, field_30) == 0x30, "obj 30");
_Static_assert(__builtin_offsetof(R6SceneInitObj, field_34) == 0x34, "obj 34");
_Static_assert(sizeof(R6SceneInitObj) == 0x3c, "obj size");
_Static_assert(sizeof(R6SceneScaleEntry) == 0x10, "scale entry size");
_Static_assert(sizeof(R6SceneCurveSlot) == 0x10, "curve slot size");
_Static_assert(__builtin_offsetof(R6SceneCurveTable, entries) == 0x24, "curve entries");
_Static_assert(__builtin_offsetof(R6SceneCurveTable, field_3c) == 0x3c, "curve 3c");
_Static_assert(__builtin_offsetof(R6SceneCurveTable, field_44) == 0x44, "curve 44");
_Static_assert(sizeof(R6SceneTenWords) == 0x28, "ten words");
_Static_assert(__builtin_offsetof(R6SceneClearBlock, field_d4) == 0xd4, "clear d4");
_Static_assert(__builtin_offsetof(R6SceneClearBlock, field_fc) == 0xfc, "clear fc");
_Static_assert(sizeof(R6SceneFlagObj) == 0x20, "flag obj size");
_Static_assert(__builtin_offsetof(R6SceneFlagObj, field_14) == 0x14, "flag 14");
_Static_assert(__builtin_offsetof(R6SceneFlagObj, field_1c) == 0x1c, "flag 1c");
_Static_assert(__builtin_offsetof(R6SceneHolder8, field_08) == 8, "holder 08");
_Static_assert(sizeof(R6SceneListMem) == 0xc, "list mem size");
_Static_assert(sizeof(R6SceneDNode) == 0x10, "dnode size");
_Static_assert(__builtin_offsetof(R6SceneCallbackObj, cb48) == 0x48, "callback 48");
_Static_assert(__builtin_offsetof(R6SceneCallbackObj, field_50) == 0x50, "callback 50");
_Static_assert(__builtin_offsetof(R6SceneSub54Obj, field_54) == 0x54, "sub 54");
_Static_assert(__builtin_offsetof(R6SceneSub54Obj, field_6c) == 0x6c, "sub 6c");
_Static_assert(__builtin_offsetof(R6SceneSub54Obj, field_f8) == 0xf8, "sub f8");
_Static_assert(sizeof(R6SceneRecord24) == 0x18, "record24 size");
_Static_assert(sizeof(R6SceneLinkNode4) == 8, "linknode4 size");
_Static_assert(sizeof(R6SceneListNodeList) == 0xc, "listnode list");
_Static_assert(__builtin_offsetof(R6SceneListOwner, list) == 0xc, "owner list");
_Static_assert(__builtin_offsetof(R6ScenePointerTriple, field_80) == 0x80, "triple ptr 80");
_Static_assert(__builtin_offsetof(R6ScenePointerTriple, field_8c) == 0x8c, "triple ptr 8c");
_Static_assert(sizeof(R6ScenePointerTriple) == 0x90, "triple ptr size");
_Static_assert(__builtin_offsetof(R6SceneTwoWords30, field_34) == 0x34, "twowords 34");
_Static_assert(sizeof(R6SceneTriIndex) == 0xc, "tri index");
_Static_assert(__builtin_offsetof(R6SceneGetterObj, field_28) == 0x28, "getter 28");
_Static_assert(__builtin_offsetof(R6SceneGetterObj, field_78) == 0x78, "getter 78");
_Static_assert(__builtin_offsetof(R6SceneCounterObj, field_40) == 0x40, "counter 40");
_Static_assert(__builtin_offsetof(R6SceneCounterObj, field_4c) == 0x4c, "counter 4c");
_Static_assert(__builtin_offsetof(R6SceneRec10, field_0c) == 0xc, "rec10 c");
_Static_assert(sizeof(R6SceneItem16) == 0x10, "item16");
_Static_assert(sizeof(R6SceneEntryU64) == 0x10, "entryu64");
_Static_assert(__builtin_offsetof(R6SceneTableObj, table) == 0x2c, "tableobj 2c");
_Static_assert(__builtin_offsetof(R6SceneTableObj, count) == 0x34, "tableobj 34");
_Static_assert(__builtin_offsetof(R6SceneNode4, next) == 8, "node4 next");
_Static_assert(__builtin_offsetof(R6SceneNode5, next) == 0x14, "node5 next");
_Static_assert(sizeof(R6SceneThreePtr) == 0xc, "threeptr");
_Static_assert(__builtin_offsetof(R6SceneDList, head) == 4, "dlist head");
_Static_assert(__builtin_offsetof(R6SceneDList, tail) == 8, "dlist tail");
_Static_assert(__builtin_offsetof(R6ScenePickObj, table) == 0x218, "pick 218");
_Static_assert(sizeof(R6SceneClampObj) == 0xc, "clamp");
_Static_assert(__builtin_offsetof(R6SceneBitsetByte, bits) == 5, "bitset bits");
_Static_assert(__builtin_offsetof(R6SceneInt16Table, entry) == 4, "int16table entry");
_Static_assert(__builtin_offsetof(R6SceneLengthRecord, length) == 4, "lenrec 4");
_Static_assert(__builtin_offsetof(R6SceneObj5620, field_18) == 0x18, "obj5620 18");
_Static_assert(__builtin_offsetof(R6SceneCell, field_c4) == 0xc4, "cell c4");
_Static_assert(__builtin_offsetof(R6SceneCell, field_11d) == 0x11d, "cell 11d");
_Static_assert(sizeof(R6SceneSevenWords) == 0x1c, "seven words");
_Static_assert(__builtin_offsetof(R6SceneRingBuf, field_04) == 4, "ring 04");
_Static_assert(__builtin_offsetof(R6SceneRingBuf, field_18) == 0x18, "ring 18");
_Static_assert(__builtin_offsetof(R6SceneRingBuf, field_20) == 0x20, "ring 20");
_Static_assert(__builtin_offsetof(R6SceneObj5630, field_10) == 0x10, "obj5630 10");
_Static_assert(__builtin_offsetof(R6SceneObj5630, field_24) == 0x24, "obj5630 24");
_Static_assert(__builtin_offsetof(R6SceneObj5630, field_28) == 0x28, "obj5630 28");
_Static_assert(sizeof(R6SceneRec16) == 0x10, "rec16");
_Static_assert(__builtin_offsetof(R6SceneU16Writer, base) == 0x20, "writer 20");
_Static_assert(__builtin_offsetof(R6SceneU16Writer, cursor) == 0x2c, "writer 2c");
_Static_assert(__builtin_offsetof(R6SceneItemTable40, field_50) == 0x50, "tbl40 50");
_Static_assert(__builtin_offsetof(R6SceneOut34, field_3e) == 0x3e, "out34 3e");
_Static_assert(__builtin_offsetof(R6SceneByteSink, cursor) == 0x38, "sink 38");
_Static_assert(__builtin_offsetof(R6SceneRegionObj, field_50) == 0x50, "region 50");
_Static_assert(__builtin_offsetof(R6SceneSubObj, field_44) == 0x44, "subobj 44");
_Static_assert(__builtin_offsetof(R6SceneObj54, field_54) == 0x54, "obj54 54");
_Static_assert(__builtin_offsetof(R6SceneObj14, field_14) == 0x14, "obj14 14");
_Static_assert(__builtin_offsetof(R6SceneU16Pair, field_06) == 6, "pair 06");
_Static_assert(sizeof(R6SceneRecAE) == 0x14, "recae");
_Static_assert(sizeof(R6SceneCheckParts) == 0x10, "checkparts");
_Static_assert(__builtin_offsetof(R6SceneObj66f0, field_18) == 0x18, "obj66f0");
_Static_assert(__builtin_offsetof(R6SceneObjA714, field_14) == 0x14, "a714");
_Static_assert(__builtin_offsetof(R6SceneTwoWords60, field_60) == 0x60, "two60");
_Static_assert(__builtin_offsetof(R6SceneBig8f8, field_8f8) == 0x8f8, "big 8f8");
_Static_assert(sizeof(R6SceneFourWords) == 0x10, "fourwords");


_Static_assert(sizeof(R6SceneObj5620) == 0x1c, "obj5620 size");
_Static_assert(__builtin_offsetof(R6SceneRec10D, field_0d) == 0xd, "rec10d d");
_Static_assert(__builtin_offsetof(R6SceneListMemX, field_0c) == 0xc, "listmemx c");



_Static_assert(sizeof(R6SceneListSrc) == 0x22, "list src size");
_Static_assert(sizeof(R6SceneListFrame) == 0x18, "list frame size");
_Static_assert(sizeof(R6SceneCopySrc) == 0x14, "copy src size");
_Static_assert(sizeof(R6SceneSplitEntry) == 0x10, "split entry size");
_Static_assert(sizeof(R6SceneHalfObj) == 0x16, "half obj size");



void r6_scene_set_args_fields(R6SceneArgsObj *self, u32 a, u32 b, u32 c, u32 d);
void r6_scene_set_float_pair_20(R6SceneVecObj *self, float x, float y);
void r6_scene_set_global_005432a4(u32 value);
void r6_scene_set_global_005432a0(u32 value);
void r6_scene_init_task(R6SceneTaskSrc *src, R6SceneTaskOut *out);
const void *r6_scene_init_state_f(R6SceneInitF *self);
float r6_scene_triple_product(const R6SceneVec3F *a, const R6SceneVec3F *b, const R6SceneVec3F *c);
u32 r6_scene_store_magic_7348(u32 *dst);
u32 r6_scene_store_magic_5348(u32 *dst);
void r6_scene_link_copy(R6SceneLinkDst *dst, const R6SceneLinkSrc *src);
u32 r6_scene_table_entry_at(const R6SceneStrideTable *table, u32 value, u32 index);
void r6_scene_time_lower(R6SceneTimeObj *self, R6SceneTimeDst *dst);
void r6_scene_c4_set(R6SceneC4Ref *ref, u32 value);
u32 r6_scene_array_slot(const R6SceneArrayRef *ref, u32 index);
u32 r6_scene_array_slot_alt(const R6SceneArrayRef *ref, u32 index);
void r6_scene_init_state_e(R6SceneInitE *self);
s32 r6_scene_alloc_slot_index(R6ScenePool *pool, R6SceneNode *node, u32 value);
const void *r6_scene_set_vtable_d(R6SceneVtblObj *self);
u32 r6_scene_thing_is_state2(R6SceneThingRef *ref);
u8 *r6_scene_sub_or_null(R6SceneObj *self, u32 flag);
void r6_scene_tagged_set40(R6SceneTagged40 *self, u32 value, u32 flag);
void r6_scene_thing_set_state2(R6SceneThingRef *ref);
u32 r6_scene_thing_byte08(R6SceneThingRef *ref);
u32 r6_scene_thing_is_state1(R6SceneThingRef *ref);
s32 r6_scene_thing_metric(R6SceneThingRef *ref, u32 nonzero);
u32 r6_scene_thing_byte09(R6SceneThingRef *ref);
s32 r6_scene_thing_byte39(R6SceneThingRef *ref);
void r6_scene_thing_clear_state2(R6SceneThingRef *ref);
void r6_scene_thing_write08(R6SceneThingRef *ref, u32 value);
void r6_scene_thing_write39(R6SceneThingRef *ref, u32 value);
void r6_scene_thing_write09(R6SceneThingRef *ref, u32 value);


u32 r6_scene_list_all_50(void);
u32 r6_scene_list_all_3c(void);
void r6_scene_list_notify_08(void);
void r6_scene_list_notify_0c(void);
void r6_scene_list_notify_10(void);
u32 r6_scene_list_all_14(void);
u32 r6_scene_list_all_18(void);
u32 r6_scene_list_all_2c(void);
u32 r6_scene_list_all_28(void);
u32 r6_scene_list_all_24(void);
u32 r6_scene_list_all_1c(void);
void r6_scene_list_notify_20(void);
u32 r6_scene_list_first_30(void);
u32 r6_scene_list_pages_44(void);
u64 r6_scene_list_sum_48(void);
u64 r6_scene_list_sum_4c(void);
u32 r6_scene_list_pages_40(void);
void r6_scene_list_notify_20_b(void);
void r6_scene_list_notify_10_b(void);
void r6_scene_list_notify_0c_b(void);
void r6_scene_list_notify_08_b(void);
u32 r6_scene_list_all_50_b(void);
u32 r6_scene_list_all_14_b(void);
u32 r6_scene_list_all_18_b(void);
u32 r6_scene_list_all_3c_b(void);

#endif

/* Image data referenced by address (the harness resolves the _<addr> suffix). */
extern const u8 r6_scene_vtable_004d2d38[];
extern const u8 r6_scene_vtable_004d2e90[];
extern const u8 r6_scene_vtable_004d2ee8[];
extern const u8 r6_scene_vtable_004d2f28[];
extern const u8 r6_scene_vtable_004d2fc8[];
extern const u8 r6_scene_vtable_004d32f8[];
extern const u8 r6_scene_vtable_004d3348[];
extern GT_PTR32(void) r6_scene_global_004dbb34;
extern GT_PTR32(void) r6_scene_global_004dbb38;
extern GT_PTR32(void) r6_scene_global_004dbb3c;
extern u32 r6_scene_global_0053c5d8;
extern u32 r6_scene_global_0053c5d4;
extern u32 r6_scene_global_0053db68;
extern GT_PTR32(R6SceneIndexEntry) r6_scene_entries_0053ca3c;
extern const s32 r6_scene_default_tags_004dbd84[];
extern GT_PTR32(R6SceneIndexEntry) r6_scene_entries_0053db6c;
extern s32 r6_scene_count_0053db70;
extern const u8 r6_scene_lab_004bbe70[];
extern float r6_scene_global_004dca14;
extern float r6_scene_global_00543204;
extern float r6_scene_global_00543208;
extern float r6_scene_global_0054320c;
extern u32 r6_scene_global_005431c0;
extern u32 r6_scene_global_005431bc;
extern u32 r6_scene_global_005432a4;
extern u32 r6_scene_global_005432a0;
extern const u8 r6_scene_fn_002d079c[];
extern const u8 r6_scene_vtable_004d3798[];
extern const u8 r6_scene_vtable_004d3b50[];
extern const u8 r6_scene_vtable_004d3b98[];
extern const u8 r6_scene_vtable_004d5328[];
extern const u8 r6_scene_vtable_004d39f8[];
extern R6SceneSplitEntry r6_scene_split_005431c4[];
extern const s16 r6_scene_table_004dbf9c[];
extern const s16 r6_scene_table_004dc19c[];
extern const s16 r6_scene_sin_fine_004dc09c[];
extern const s32 r6_scene_sin_coarse_004dbed8[];
extern u32 r6_scene_global_004dca28;
extern u32 r6_scene_global_00543450;
typedef void (*R6SceneCb)(void);
extern GT_FNPTR32(R6SceneCb) r6_scene_cb_0053db04;
extern GT_FNPTR32(R6SceneCb) r6_scene_cb_0053db08;
extern const char r6_scene_str_004b0b38[];
extern const char r6_scene_str_004b0b40[];
extern GT_PTR32(void) r6_scene_global_005733f4;
extern const u8 r6_scene_vtable_004d66f0[];
extern const u8 r6_scene_vtable_004d68d8[];

extern u32 r6_scene_global_004dca24;
extern u32 r6_scene_global_00564d5c;
extern u32 r6_scene_global_00565168;
extern u32 r6_scene_global_0056520c;
extern const u8 r6_scene_global_00565278[];
extern u32 r6_scene_global_005654c0;
extern u32 r6_scene_global_005654c4;
extern const u8 r6_scene_vtable_004d5630[];
extern const u8 r6_scene_vtable_004d5660[];
extern const u8 r6_scene_vtable_004d66c0[];

extern const s8 r6_scene_utf8_len_0048f16c[];
extern const u16 r6_scene_date_table_0048f26c[];
extern GT_PTR32(void) r6_scene_global_005733e0;
extern GT_PTR32(void) r6_scene_global_005733e4;
extern u8 r6_scene_global_00564ae0;
extern GT_PTR32(R6SceneNode5) r6_scene_global_00564adc;
extern u8 r6_scene_table_00564b50[];
extern u32 r6_scene_global_00564b70;
extern u32 r6_scene_global_00564a80;
extern u32 r6_scene_global_00564a84;
extern const u8 r6_scene_lab_0031d9a0[];
extern const u8 r6_scene_vtable_004d5360[];
extern const u8 r6_scene_vtable_004d5370[];
extern const u8 r6_scene_vtable_004d5498[];
extern const u8 r6_scene_vtable_004d5518[];
extern const u8 r6_scene_vtable_004d5620[];

extern GT_PTR32(void) r6_scene_global_0057334c;
extern GT_PTR32(void) r6_scene_global_005733d8;
extern GT_PTR32(R6SceneDNode) r6_scene_global_005733dc;
extern u32 r6_scene_global_00564a28;
extern u8 r6_scene_global_00564a24;
extern R6SceneForwardList r6_scene_list_005648ec;
extern R6SceneBackList r6_scene_list_005648fc;
extern const u8 r6_scene_global_0056496c[];
extern const u8 r6_scene_fn_0030c94c[];
extern const u8 r6_scene_lab_0030c590[];
extern const u8 r6_scene_lab_0030c588[];
extern const u8 r6_scene_lab_00313ac8[];
extern const u8 r6_scene_fn_003274d8[];
extern const u8 r6_scene_fn_00331840[];

/* Sibling entry points (declared here so the synthetic context generator sees the
 * register shapes; the two scene resets tail-call into the 0x308c04/0x3165b4 bodies). */
extern void r6_scene_sub_reset_00308c04(void *sub);
extern void r6_scene_sub_fini_003165b4(void *sub);

void scene_reset_objects(R6SceneObj *self);
void scene_reset_objects_alt(R6SceneObj *self);
void r6_scene_init_state8(R6SceneState8 *self);
void r6_scene_reset_node_state(R6SceneNodeState *self);
void r6_scene_clamp_field_min(R6SceneFloatPair *self);
void r6_scene_store_owner_float(R6SceneOwner *self, float value);
float r6_scene_height_factor(R6SceneScale *self, float x, float y);
u32 r6_scene_table_word(R6SceneWordTable *self, s32 index);
u8 *r6_scene_record_at(R6SceneRecordTable *self, u32 index);
u32 r6_scene_pointer_word(R6ScenePointerTable *self, u32 index);
void r6_scene_relocate_word(R6SceneWord1 *self, u32 delta);
void r6_scene_relocate_words(R6SceneWord8 *self, u32 delta);
void r6_scene_init_callback(R6SceneCallback *self, u32 value, u32 flags);
const void *r6_scene_set_vtable(R6SceneVtblObj *self);
void r6_scene_init_a(R6SceneInitA *self);
void r6_scene_init_b(R6SceneInitB *self);
void r6_scene_init_c(R6SceneInitC *self);
void r6_scene_init_d(R6SceneInitD *self);
void r6_scene_clear_pair(R6ScenePair *self);
void *r6_scene_swap_global_a(void *value);
void *r6_scene_swap_global_b(void *value);
void *r6_scene_swap_global_c(void *value);
u32 r6_scene_swap_global_d(u32 value);
void r6_scene_release_vtable(R6SceneVtblObj *self); /* 0x2d3df8 */
u32 r6_scene_map_stride(u32 selector, u32 value, u32 unused_a2, u32 value6);
u32 r6_scene_next_random(u32 *state);
u32 r6_scene_global_get_0053c5d4(void);
R6SceneTagObj *r6_scene_tag_check(R6SceneTagObj *self);
void r6_scene_clear_five(R6SceneFiveWords *self);
u32 r6_scene_scale32(u32 value);
s32 r6_scene_scale_trunc(R6SceneScaler *self, s32 count, float scale);
u32 r6_scene_pack_tag(u32 unused_a0, R6SceneTagObj *self, u32 word);
u32 r6_scene_pick_nonzero(u32 first, u32 second);
void r6_scene_init_bytes(R6SceneByteState *self);
void r6_scene_tag_set(R6SceneTagTable *self, u32 index, s32 value);
s32 r6_scene_tag_get(R6SceneTagTable *self, u32 index);
void r6_scene_index_store(s32 index, u32 field_10, u32 field_14);
s32 r6_scene_index_byte(s32 index);
u64 r6_scene_index_diff(s32 index);
s32 r6_scene_ring_span(R6SceneRing *self);
s32 r6_scene_ring_slot(R6SceneRing *self, s32 index);
u8 *r6_scene_ring_base(R6SceneRing *self);
u8 *r6_scene_ring_cell(R6SceneRing *self, s32 index);
u32 r6_scene_swap_global_e(u32 value);

void r6_scene_table_clear_flag(s32 index);
u32 r6_scene_table_get_pair(s32 index, u32 *out18, u32 *out1c);
u32 r6_scene_inner_get_2b0(R6SceneOuter *self);
void r6_scene_inner_set_2b0(R6SceneOuter *self, u32 value);
void r6_scene_inner_set_2b4(R6SceneOuter *self, u32 value);
u32 r6_scene_inner_get_2b8(R6SceneOuter *self);
u32 r6_scene_inner_get_2bc(R6SceneOuter *self);
void r6_scene_inner_set_2bc(R6SceneOuter *self, u32 value);
void r6_scene_inner_set_tag3(R6SceneOuter *self, u32 value);
void r6_scene_inner_set_tag3v(R6SceneOuter *self, u32 a, u32 b, u32 c);
void r6_scene_inner_set_vec3(R6SceneOuter *self, float x, float y, float z);
void r6_scene_inner_get_vec3(R6SceneOuter *self, float *out);
const void *r6_scene_set_lab_ptr(GT_PTR32(const void) *slot);
void r6_scene_ref_set_float50(R6SceneRef *ref, float value);
void r6_scene_ref_set_00(R6SceneRef *ref, u32 value);
void r6_scene_ref_set_04(R6SceneRef *ref, u32 value);
void r6_scene_ref_set_34(R6SceneRef *ref, u32 value);
void r6_scene_ref_set_4c(R6SceneRef *ref, u32 value);
u32 r6_scene_ref_get_4c(R6SceneRef *ref);
u32 r6_scene_ref_get_55(R6SceneRef *ref);
float r6_scene_ref_get_50(R6SceneRef *ref);
void r6_scene_state_reset(R6SceneStateSlot *slot, R6SceneStateSrc *src, u32 value);
void r6_scene_quad_init(R6SceneQuad *self, float x, float y, float z, float w);
float r6_scene_quad_mix(float a, float b, float c, float d, float e);
void r6_scene_set_pair_zero(R6ScenePair2 *self, u32 value);
void r6_scene_set_vec_f04(R6SceneVecObj *self, float value);
void r6_scene_set_vec_f08(R6SceneVecObj *self, float value);
void r6_scene_set_vec_f0c(R6SceneVecObj *self, float value);
void r6_scene_set_vec_f10(R6SceneVecObj *self, float value);
void r6_scene_set_triple_14(R6SceneVecObj *self, float a, float b, float c);
void r6_scene_set_triple_20(R6SceneVecObj *self, float a, float b, float c);
void r6_scene_set_triple_2c(R6SceneVecObj *self, float a, float b, float c);
void r6_scene_copy_triple_14(R6SceneVecObj *self, const float *src);
void r6_scene_copy_triple_20(R6SceneVecObj *self, const float *src);
void r6_scene_copy_triple_2c(R6SceneVecObj *self, const float *src);
const void *r6_scene_set_vtable_b(R6SceneVtblObj *self);
const void *r6_scene_set_vtable_c(R6SceneVtblObj *self);
float r6_scene_ratio_minus(R6SceneVecObj *self);
float r6_scene_ratio_plus(R6SceneVecObj *self);
float r6_scene_ratio_elem(R6SceneRatioElem *self);
void r6_scene_clear_bits(R6SceneBits *self);
void r6_scene_set_bit(R6SceneBits *self, s32 index);
u32 r6_scene_magic_pair_match(const u32 *word);
u32 r6_scene_magic_single_match(const u32 *word);
u32 r6_scene_size_count(const R6SceneSizeObj *self);
void r6_scene_count_dec(R6SceneHalfObj *self);
void r6_scene_split_set(s32 index, u32 p0, u32 p1, u32 p2, u32 p3);
void r6_scene_split_selector_set(u32 value);
void r6_scene_set_global_005431bc(u32 value);
void r6_scene_set_global_floats(float x, float y, float z);
u32 r6_scene_status_is_negative(const R6SceneStatusHalf *self);
R6SceneListFrame *r6_scene_list_frame_init(const R6SceneListSrc *src, R6SceneListFrame *frame);
void r6_scene_copy_pair_fields(R6SceneCopyDst *dst, const R6SceneCopySrc *src);
u32 r6_scene_threshold_class(float x);


void r6_scene_set_args_fields(R6SceneArgsObj *self, u32 a, u32 b, u32 c, u32 d);
void r6_scene_set_float_pair_20(R6SceneVecObj *self, float x, float y);
void r6_scene_set_global_005432a4(u32 value);
void r6_scene_set_global_005432a0(u32 value);
void r6_scene_init_task(R6SceneTaskSrc *src, R6SceneTaskOut *out);
const void *r6_scene_init_state_f(R6SceneInitF *self);
float r6_scene_triple_product(const R6SceneVec3F *a, const R6SceneVec3F *b, const R6SceneVec3F *c);
u32 r6_scene_store_magic_7348(u32 *dst);
u32 r6_scene_store_magic_5348(u32 *dst);
void r6_scene_link_copy(R6SceneLinkDst *dst, const R6SceneLinkSrc *src);
u32 r6_scene_table_entry_at(const R6SceneStrideTable *table, u32 value, u32 index);
void r6_scene_time_lower(R6SceneTimeObj *self, R6SceneTimeDst *dst);
void r6_scene_c4_set(R6SceneC4Ref *ref, u32 value);
u32 r6_scene_array_slot(const R6SceneArrayRef *ref, u32 index);
u32 r6_scene_array_slot_alt(const R6SceneArrayRef *ref, u32 index);
void r6_scene_init_state_e(R6SceneInitE *self);
s32 r6_scene_alloc_slot_index(R6ScenePool *pool, R6SceneNode *node, u32 value);
const void *r6_scene_set_vtable_d(R6SceneVtblObj *self);
u32 r6_scene_thing_is_state2(R6SceneThingRef *ref);
u8 *r6_scene_sub_or_null(R6SceneObj *self, u32 flag);
void r6_scene_tagged_set40(R6SceneTagged40 *self, u32 value, u32 flag);
void r6_scene_thing_set_state2(R6SceneThingRef *ref);
u32 r6_scene_thing_byte08(R6SceneThingRef *ref);
u32 r6_scene_thing_is_state1(R6SceneThingRef *ref);
s32 r6_scene_thing_metric(R6SceneThingRef *ref, u32 nonzero);
u32 r6_scene_thing_byte09(R6SceneThingRef *ref);
s32 r6_scene_thing_byte39(R6SceneThingRef *ref);
void r6_scene_thing_clear_state2(R6SceneThingRef *ref);
void r6_scene_thing_write08(R6SceneThingRef *ref, u32 value);
void r6_scene_thing_write39(R6SceneThingRef *ref, u32 value);
void r6_scene_thing_write09(R6SceneThingRef *ref, u32 value);

void r6_scene_step_limit(R6SceneStepObj *self, s32 limit);
void r6_scene_dyn_select_refresh(R6SceneDynCache *self);
void r6_scene_init_obj_a(R6SceneInitObj *self);
void r6_scene_init_obj_b(R6SceneInitObj *self);
const void *r6_scene_set_vtable_e(R6SceneVtblObj *self);
void r6_scene_curve_set_slot(R6SceneCurveTable *self, u32 index, s32 value);
void r6_scene_curve_update_slot(R6SceneCurveTable *self, u32 index, s32 value);
void r6_scene_init_curve_fields(R6SceneCurveTable *self, u32 value);
s32 r6_scene_sin_lookup(u32 angle);
s32 r6_scene_size_for_format(u32 format, s32 width, s32 unused_a2, s32 third, s32 unused_t0, s32 size);
s32 r6_scene_angle_interp(u32 angle);
void r6_scene_reflect_matrix(float *out, const float *normal, const float *plane);
void r6_scene_thing_set_field04(R6SceneThingRef *ref, u32 value);
void r6_scene_thing_write00_masked(R6SceneThingRef *ref, u32 value);
void r6_scene_thing_set_3c(R6SceneThingRef *ref, u32 flag, s16 value);
void r6_scene_clear_ten_words(R6SceneTenWords *self);
void r6_scene_set_global_004dca28(u32 value);
void r6_scene_set_global_00543450(u32 value);
void r6_scene_clear_block(R6SceneClearBlock *self);
const char *r6_scene_get_str_004b0b38(void);
const char *r6_scene_get_str_004b0b40(void);
void r6_scene_call_cb_0053db04(void);
void r6_scene_call_cb_0053db08(void);
const void *r6_scene_set_vtable_3b50(R6SceneVtblObj *self);
void r6_scene_flag_obj_reset(R6SceneFlagObj *self);
void r6_scene_flag_obj_init(R6SceneFlagObj *self);
u32 r6_scene_holder_get(R6SceneHolder8 *self);
const void *r6_scene_set_vtable_3b98(R6SceneVtblObj *self);
void r6_scene_listmem_push(R6SceneListMem *self);
void r6_scene_listmem_push_d8(R6SceneListMem *self);
void r6_scene_sub54_init_fn(R6SceneSub54Obj *self);
void r6_scene_sub54_init_labels(R6SceneSub54Obj *self);
void r6_scene_sub54_set_pair(R6SceneSub54Obj *self, u32 a, u32 b);
void r6_scene_callback_init(R6SceneCallbackObj *self, u32 value);
void r6_scene_callback_fire(R6SceneCallbackObj *self);
void r6_scene_pointer_triple_set(R6ScenePointerTriple *self, const R6SceneTripleSrc *src);
void r6_scene_clear_record24(R6SceneRecord24 *self);
void r6_scene_dnode_push(R6SceneDNode *node, u32 a, u32 b);
void r6_scene_list_append(R6SceneListOwner *self, R6SceneLinkNode4 *node);
void r6_scene_back_list_append(R6SceneLinkNode4 *node);
void r6_scene_forward_list_append(R6SceneForwardNode *node);
const void *r6_scene_global_ptr_0056496c(void);
void r6_scene_set_global_00564a28(u32 value);
void r6_scene_set_global_00564a24(void);
void r6_scene_two_words_set(R6SceneTwoWords30 *self, u32 unused, u32 a, u32 b);
u32 r6_scene_status_class(s32 status);
void *r6_scene_alloc_aligned(u32 size, u32 aligned);
s32 r6_scene_sub_8(s32 value);
void r6_scene_set_global_004dca24(u32 unused, u32 value);
u32 r6_scene_cell_get_11d(R6SceneCellRef *ref);
void r6_scene_cell_set_11c_zero(R6SceneCellRef *ref);
void r6_scene_cell_set_11c_one(R6SceneCellRef *ref);
void r6_scene_cell_set_c4(R6SceneCellRef *ref, u32 index, u32 value);
u32 r6_scene_cell_get_c4(R6SceneCellRef *ref, u32 index);
void r6_scene_clear_obj_7words(R6SceneSevenWords *self);
u32 r6_scene_check_fff7eec5(const u32 *word);
void r6_scene_bswap_add(R6SceneBswap *self, u32 value);
u32 r6_scene_set_a8_two(u32 unused, R6SceneObjA8 *obj);
u32 r6_scene_ring_advance_write(R6SceneRingBuf *self, s32 count);
u32 r6_scene_ring_advance_read(R6SceneRingBuf *self, s32 count);
u8 *r6_scene_ring_addr_base(R6SceneRingBuf *self, s32 count);
s32 r6_scene_ring_used_write(R6SceneRingBuf *self);
s32 r6_scene_ring_free_read(R6SceneRingBuf *self);
void r6_scene_ring_init(R6SceneRingBuf *self, u8 *a, u32 b, u32 c);
void r6_scene_ring_init_limits(R6SceneRingBuf *self);
void r6_scene_ring_set_span(R6SceneRingBuf *self, u32 a, u32 b);
void r6_scene_obj5630_init(R6SceneObj5630 *self);
const void *r6_scene_set_vtable_5660(R6SceneVtblObj *self);
const void *r6_scene_set_vtable_5630(R6SceneVtblObj *self);
void r6_scene_rec16_init(R6SceneRec16 *self, u16 value);
void r6_scene_u16writer_reset(R6SceneU16Writer *self);
u32 r6_scene_u16writer_push(R6SceneU16Writer *self, u16 value);
void r6_scene_inc_table40(R6SceneItemTable40 *self, u32 index);
void r6_scene_inc_table48(R6SceneItemTable40 *self, u32 index);
void r6_scene_inc_table50(R6SceneItemTable40 *self, u32 index);
void r6_scene_out34_reset(R6SceneOut34 *self);
void r6_scene_byte_sink_put(R6SceneByteSink *self, u8 value);
void r6_scene_region_bind(R6SceneRegionObj *self, const u8 *base);
void r6_scene_set_top_pair(R6SceneTwoWords20 *self, u32 unused, u32 a, u32 b);
const void *r6_scene_set_vtable_66c0(R6SceneVtblObj *self);
s32 r6_scene_diff_44_3c(R6SceneSubObj *self);
u32 r6_scene_set_d950_bit(u32 unused, u8 *out);
u32 r6_scene_global_00565168_is_two(void);
u32 r6_scene_global_00565168_is_one(void);
void r6_scene_dec_global_0056520c(void);
const void *r6_scene_ptr_00565278(void);
u32 r6_scene_set_globals_005654c0(u32 a, u32 b);
u32 r6_scene_increment_010(R6SceneWords5 *self);
void r6_scene_set_obj54(R6SceneObj54 *self, u32 a, u32 b, u32 c);
void r6_scene_set_obj14(R6SceneObj14 *self, u32 a, u32 b, u32 c);
u32 r6_scene_byteobj_set_01(R6SceneByteObj *self);
void r6_scene_u16pair_set(R6SceneU16Pair *self, u32 value);
void r6_scene_u16swap_set(R6SceneU16Swap *self, u32 value);
u32 r6_scene_u16swap_get(R6SceneU16Swap *self);
void r6_scene_store_minus_one(u32 *out);
void r6_scene_clear_two_words(u32 *out);
s32 r6_scene_return_minus_one(u32 value1, u32 value2);
float r6_scene_lerp(float a, float b, float c);
u32 r6_scene_take_004(R6SceneRingBuf *self);
u32 r6_scene_flag_00564d5c(void);
void r6_scene_rec_ae_init(R6SceneRecAE *self, u32 a, u32 b);
void r6_scene_rec_ae_init_one(R6SceneRecAE *self, u32 a);
void r6_scene_clear_a714(R6SceneObjA714 *self);
void r6_scene_pair20_increment(R6SceneTwoWords20 *self);
s32 r6_scene_clamp_3f_to_6f(s32 value);
u32 r6_scene_big8f8_in_range(R6SceneBig8f8 *self, s32 index);
u32 r6_scene_check_parts(R6SceneCheckParts *self);
u32 r6_scene_entry18(u32 base, u32 index);
u32 r6_scene_clamp_limit_60(R6SceneTwoWords60 *self, u32 value);
void r6_scene_listmem_push_f4(R6SceneListMem *self);
void r6_scene_obj66f0_init(R6SceneObj66f0 *self);
void r6_scene_obj66f0_init_args(R6SceneObj66f0 *self, u32 a, u32 b, u32 c);
const void *r6_scene_set_vtable_68d8(R6SceneFourWords *self);
void r6_scene_clear_005654c0_if_zero(u32 value);


u8 *r6_scene_utf8_encode(u8 *out, u32 code, u32 advance);
u32 r6_scene_utf8_decode(GT_PTR32(const u8) *cursor, u32 advance);
s32 r6_scene_time_to_seconds(s32 hours, s32 minutes, s32 seconds);
s64 r6_scene_time64_bias(s32 a, s32 b);
u32 r6_scene_seconds_to_bytes(s32 seconds);
void r6_scene_node4_push(R6SceneNode4 *node, u32 a, u32 b);
u32 r6_scene_bit_test_a(const u32 *word, u32 bit);
u32 r6_scene_bit_test_b(const u32 *word, u32 bit);
void r6_scene_counter_init(R6SceneCounterObj *self);
void r6_scene_copy_0c_to_4(R6SceneWords5 *self);
void r6_scene_clear_three_words(R6SceneThreePtr *self);
void r6_scene_ring_step(R6SceneTriIndex *self);
void r6_scene_copy_08_to_04(R6SceneWords5 *self);
u32 r6_scene_get_28_from_second(void *unused, R6SceneGetterObj *obj);
u32 r6_scene_get_78_from_second(void *unused, R6SceneGetterObj *obj);
u64 r6_scene_get_u64_00564a80(void);
void r6_scene_clear_record14(R6SceneRec10 *self);
u64 r6_scene_table_get_u64(R6SceneTableObj *self, u32 index);
void r6_scene_set_8_zero_0(R6SceneThreePtr *self, u32 value);
void r6_scene_set_8_stamp6(R6SceneThreePtr *self, u32 value);
void r6_scene_node5_push(R6SceneNode5 *node, u32 a, u32 b, u32 c);
const void *r6_scene_set_vtable_5360(R6SceneVtblObj *self);
const void *r6_scene_set_vtable_5370(R6SceneVtblObj *self);
void r6_scene_set_global_00564ae0_zero(void);
void r6_scene_listmem_push_5360(R6SceneListMemX *self, u32 value);
void r6_scene_init_struct_d(R6SceneRec10D *self);
u32 r6_scene_increment_004(R6SceneWords5 *self);
const void *r6_scene_get_00(R6SceneThreePtr *self);
u32 r6_scene_get_04(R6SceneThreePtr *self);
void r6_scene_dlist_append(R6SceneDList *list, R6SceneDListNode *node);
void r6_scene_dlist_remove(R6SceneDList *list, R6SceneDListNode *node);
void r6_scene_dlist_splice(R6SceneDList *list, R6SceneDListNode *a, R6SceneDListNode *b);
void r6_scene_set_vptr_and_zeros(R6SceneThreePtr *self, const void *value);
void r6_scene_init_vtable_5498_and_zeros(R6SceneThreePtr *self);
const void *r6_scene_set_vtable_5498(R6SceneVtblObj *self);
void r6_scene_clear_pair_04_08(R6SceneThreePtr *self);
u32 r6_scene_table_pick(R6ScenePickObj *self, u32 index, u32 flags, u32 invert);
void r6_scene_clamp_to_pair(R6SceneClampObj *self, s32 value);
void r6_scene_clamp_tail_0031c760(R6SceneClampObj *self);
s32 r6_scene_diff_08_04(R6SceneClampObj *self);
void r6_scene_set_triple(R6SceneClampObj *self, s32 a, s32 b, s32 c);
void *r6_scene_entry_ptr_00564b50(u32 index);
void r6_scene_set_global_00564b70(u32 value);
u32 r6_scene_bitset_test(R6SceneBitsetByte *self, s32 index);
u32 r6_scene_bitset_byte(R6SceneBitsetByte *self, s32 index);
s32 r6_scene_int16_table_get(R6SceneInt16Table *self, s32 index);
void r6_scene_bitset_set(R6SceneBitsetByte *self, s32 index, u32 set);
u8 *r6_scene_record_next(R6SceneLengthRecord *rec);
u8 *r6_scene_record_next_b(R6SceneLengthRecord *rec);
const void *r6_scene_set_vtable_5518_a(R6SceneVtblObj *self);
const void *r6_scene_set_vtable_5518_b(R6SceneVtblObj *self);
const void *r6_scene_set_vtable_5518_c(R6SceneVtblObj *self);
const void *r6_scene_set_vtable_5518_d(R6SceneVtblObj *self);
const void *r6_scene_lab_ptr_0031d9a0(void);
void r6_scene_obj5620_init_a(R6SceneObj5620 *self);
void r6_scene_obj5620_init_b(R6SceneObj5620 *self, u32 a, u32 b, u32 c);
const void *r6_scene_set_vtable_5620(R6SceneVtblObj *self);




void r6_scene_clear_9638(R6SceneBigObj9638 *self);
R6SceneVec3F *r6_scene_vec_step_toward(float target, float factor, R6SceneVec3F *vec);
void r6_scene_arena_relink(R6SceneArena *arena, R6SceneArenaNode *node, R6SceneArenaNode *source);
void *r6_scene_freelist_pop(R6SceneFreeList *list);
void r6_scene_freelist_push(R6SceneFreeList *list, R6SceneFreeNode *node);
void r6_scene_rec22_set_tail(R6SceneRec22 *self, const R6ScenePacked6 *src);
void r6_scene_callback_self_call(R6SceneTailCbObj *self);
void r6_scene_cursor_limit(R6SceneCursor *self, u32 count);
u32 r6_scene_word_bitset_test(R6SceneBitsetWords *self, u32 index);
R6SceneArenaNode *r6_scene_arena_insert(R6SceneArena *arena, R6SceneArenaNode *base, u32 offset);
void r6_scene_arena_release(R6SceneArena *arena, R6SceneArenaNode *node);
float r6_scene_bits_to_float(u32 bits);
void r6_scene_rec28_reset(R6SceneRec28 *self);
float r6_scene_fmod_wrap(float value, float modulus, u8 wrap);
void r6_scene_record_copy(R6SceneFieldRecord *dst, const R6SceneFieldRecord *src);
u32 r6_scene_half_table_set(R6SceneHalfTable *self, s32 raw_index, s32 raw_value);
u32 r6_scene_size_class(u32 unused, u32 value);
R6SceneVec3F *r6_scene_vec_damped_step(float k, float damp, R6SceneVec3F *vec);
R6SceneBitsetWords *r6_scene_word_bitset_set(R6SceneBitsetWords *self, u32 index, u8 on);
R6SceneChunk *r6_scene_chunk_merge(void *owner, R6SceneChunk *chunk, R6SceneChunk *target);
void r6_scene_rec22_clear(R6SceneRec22 *self);
void r6_scene_tag_write_negated(R6SceneTagSource *self, R6SceneTag8 *out);
void r6_scene_byte_reader_init(R6SceneByteReader *self, const u8 *data, s32 length);
u32 r6_scene_rng_step(R6SceneRng *rng);
u64 r6_scene_rate_entry_get(R6SceneRateTable *self, s32 value);
void r6_scene_refobj_init(R6SceneVtblObj40 *self, R6SceneRefSource *src);
void r6_scene_tag_write_var(R6SceneTagKind *self, R6SceneTag10 *out, u32 value);
void r6_scene_refobj_init_two(R6SceneVtblObj40 *self, u16 a, u16 b, R6SceneRefSource *src);
u32 r6_scene_chunk_valid(R6SceneChunkDesc *desc, const R6SceneChunkCandidate *candidate);
void r6_scene_rec22_copy(R6SceneRec22 *dst, const R6SceneRec22 *src);
R6SceneRange *r6_scene_range_align(R6SceneRange *out, const R6SceneRange *in, u32 align);
void r6_scene_refobj_init_pair(R6SceneVtblObj40 *self, u16 a, R6SceneRefSource *src1, R6SceneRefSource *src2);
void r6_scene_row_header(R6SceneRowKind *self, R6SceneRowHeader *out);
u32 r6_scene_type_code(u32 unused, u32 type);
void r6_scene_slot_alloc(R6SceneSlotPool *self, u32 value);
s32 r6_scene_date_to_days(s32 year, s32 month, s32 day);
s32 r6_scene_range_class(u32 mode, s32 value);
void r6_scene_hsv_to_rgb(float h, float s, float v, float *r_out, float *g_out, float *b_out);
void r6_scene_rgb_to_hsv(float r, float g, float b, float *h_out, float *s_out, float *v_out);
u32 r6_scene_classify(u32 value, u32 kind);


/* 0x3090c8..0x309a60: global item list at 0x57334c and its virtual dispatch table. */
typedef u32 (*GtFn_R6SceneGlobalVtbl_slot_00)(void *);
typedef u32 (*GtFn_R6SceneGlobalVtbl_slot_04)(void *);
typedef u32 (*GtFn_R6SceneGlobalVtbl_slot_08)(void *);
typedef void (*GtFn_R6SceneGlobalVtbl_slot_0c)(void *);
typedef void (*GtFn_R6SceneGlobalVtbl_slot_10)(void *);
typedef u32 (*GtFn_R6SceneGlobalVtbl_slot_14)(void *);
typedef u32 (*GtFn_R6SceneGlobalVtbl_slot_18)(void *);
typedef u32 (*GtFn_R6SceneGlobalVtbl_slot_1c)(void *);
typedef void (*GtFn_R6SceneGlobalVtbl_slot_20)(void *);
typedef u32 (*GtFn_R6SceneGlobalVtbl_slot_24)(void *);
typedef u32 (*GtFn_R6SceneGlobalVtbl_slot_28)(void *);
typedef u32 (*GtFn_R6SceneGlobalVtbl_slot_2c)(void *);
typedef u32 (*GtFn_R6SceneGlobalVtbl_slot_30)(void *);
typedef u32 (*GtFn_R6SceneGlobalVtbl_slot_34)(void *, void *, void *, void *, void *, float);
typedef u32 (*GtFn_R6SceneGlobalVtbl_slot_38)(void *, void *, void *, void *, void *, float, float, u32);
typedef u32 (*GtFn_R6SceneGlobalVtbl_slot_3c)(void *, void *, void *, u32, u32, u32, float, float, float, float);
typedef u64 (*GtFn_R6SceneGlobalVtbl_slot_40)(void *);
typedef u64 (*GtFn_R6SceneGlobalVtbl_slot_44)(void *);
typedef u64 (*GtFn_R6SceneGlobalVtbl_slot_48)(void *);
typedef u64 (*GtFn_R6SceneGlobalVtbl_slot_4c)(void *);
typedef u32 (*GtFn_R6SceneGlobalVtbl_slot_50)(void *);
typedef u32 (*GtFn_R6SceneGlobalVtbl_slot_54)(void *, void *, void *, void *, float, u32, u32);
typedef u32 (*GtFn_R6SceneGlobalVtbl_slot_58)(void *);
typedef u32 (*GtFn_R6SceneGlobalVtbl_slot_5c)(void *);
typedef u32 (*GtFn_R6SceneGlobalVtbl_slot_60)(void *);
typedef u32 (*GtFn_R6SceneGlobalVtbl_slot_64)(void *, void *, void *, u32);
typedef struct R6SceneGlobalVtbl {
    GT_FNPTR32(GtFn_R6SceneGlobalVtbl_slot_00) slot_00;
    GT_FNPTR32(GtFn_R6SceneGlobalVtbl_slot_04) slot_04;
    GT_FNPTR32(GtFn_R6SceneGlobalVtbl_slot_08) slot_08;
    GT_FNPTR32(GtFn_R6SceneGlobalVtbl_slot_0c) slot_0c;
    GT_FNPTR32(GtFn_R6SceneGlobalVtbl_slot_10) slot_10;
    GT_FNPTR32(GtFn_R6SceneGlobalVtbl_slot_14) slot_14;
    GT_FNPTR32(GtFn_R6SceneGlobalVtbl_slot_18) slot_18;
    GT_FNPTR32(GtFn_R6SceneGlobalVtbl_slot_1c) slot_1c;
    GT_FNPTR32(GtFn_R6SceneGlobalVtbl_slot_20) slot_20;
    GT_FNPTR32(GtFn_R6SceneGlobalVtbl_slot_24) slot_24;
    GT_FNPTR32(GtFn_R6SceneGlobalVtbl_slot_28) slot_28;
    GT_FNPTR32(GtFn_R6SceneGlobalVtbl_slot_2c) slot_2c;
    GT_FNPTR32(GtFn_R6SceneGlobalVtbl_slot_30) slot_30;
    GT_FNPTR32(GtFn_R6SceneGlobalVtbl_slot_34) slot_34;
    GT_FNPTR32(GtFn_R6SceneGlobalVtbl_slot_38) slot_38;
    GT_FNPTR32(GtFn_R6SceneGlobalVtbl_slot_3c) slot_3c;
    GT_FNPTR32(GtFn_R6SceneGlobalVtbl_slot_40) slot_40;
    GT_FNPTR32(GtFn_R6SceneGlobalVtbl_slot_44) slot_44;
    GT_FNPTR32(GtFn_R6SceneGlobalVtbl_slot_48) slot_48;
    GT_FNPTR32(GtFn_R6SceneGlobalVtbl_slot_4c) slot_4c;
    GT_FNPTR32(GtFn_R6SceneGlobalVtbl_slot_50) slot_50;
    GT_FNPTR32(GtFn_R6SceneGlobalVtbl_slot_54) slot_54;
    GT_FNPTR32(GtFn_R6SceneGlobalVtbl_slot_58) slot_58;
    GT_FNPTR32(GtFn_R6SceneGlobalVtbl_slot_5c) slot_5c;
    GT_FNPTR32(GtFn_R6SceneGlobalVtbl_slot_60) slot_60;
    GT_FNPTR32(GtFn_R6SceneGlobalVtbl_slot_64) slot_64;
} R6SceneGlobalVtbl;

typedef struct R6SceneGlobalItem {
    GT_PTR32(const R6SceneGlobalVtbl) vtbl;
} R6SceneGlobalItem;

typedef struct R6SceneGlobalNode {
    GT_PTR32(struct R6SceneGlobalNode) next;
    GT_PTR32(R6SceneGlobalItem) item;
} R6SceneGlobalNode;

#if __SIZEOF_POINTER__ == 4
_Static_assert(__builtin_offsetof(R6SceneGlobalVtbl, slot_30) == 0x30, "global vtbl 30");
_Static_assert(__builtin_offsetof(R6SceneGlobalVtbl, slot_60) == 0x60, "global vtbl 60");
_Static_assert(__builtin_offsetof(R6SceneGlobalVtbl, slot_64) == 0x64, "global vtbl 64");
_Static_assert(__builtin_offsetof(R6SceneGlobalItem, vtbl) == 0, "global item vtbl");
_Static_assert(__builtin_offsetof(R6SceneGlobalNode, item) == 4, "global node item");
#endif
u32 r6_scene_list_all_50(void);
u32 r6_scene_list_all_3c(void);
void r6_scene_list_notify_08(void);
void r6_scene_list_notify_0c(void);
void r6_scene_list_notify_10(void);
u32 r6_scene_list_all_14(void);
u32 r6_scene_list_all_18(void);
u32 r6_scene_list_all_2c(void);
u32 r6_scene_list_all_28(void);
u32 r6_scene_list_all_24(void);
u32 r6_scene_list_all_1c(void);
void r6_scene_list_notify_20(void);
u32 r6_scene_list_first_30(void);
u32 r6_scene_list_pages_44(void);
u64 r6_scene_list_sum_48(void);
u64 r6_scene_list_sum_4c(void);
u32 r6_scene_list_pages_40(void);
void r6_scene_list_notify_20_b(void);
void r6_scene_list_notify_10_b(void);
void r6_scene_list_notify_0c_b(void);
void r6_scene_list_notify_08_b(void);
u32 r6_scene_list_all_50_b(void);
u32 r6_scene_list_all_14_b(void);
u32 r6_scene_list_all_18_b(void);
u32 r6_scene_list_all_3c_b(void);

/* 0x2cc7b8..0x30cfff supporting object layouts (Range 6c). */
typedef struct R6SceneSoundChannel {
    u8 pad_000[0x10];
    s32 field_10;
} R6SceneSoundChannel;

struct R6SceneCallbackCall;
typedef void (*GtFn_R6SceneCallbackCall_fn)(u32, struct R6SceneCallbackCall *);
typedef struct R6SceneCallbackCall {
    u8 pad_000[0x0c];
    GT_FNPTR32(GtFn_R6SceneCallbackCall_fn) fn;
    u32 field_10;
} R6SceneCallbackCall;

struct R6SceneMemberFn;
typedef void (*GtFn_R6SceneMemberFn_fn)(struct R6SceneMemberFn *);
typedef struct R6SceneMemberFn {
    u8 pad_000[0x34];
    GT_FNPTR32(GtFn_R6SceneMemberFn_fn) fn;
} R6SceneMemberFn;

typedef struct R6SceneStopObj {
    GT_PTR32(const R6SceneGlobalVtbl) vtbl;
    u8 pad_004[0x40];
    u32 field_44;
    u8 pad_048[0x14];
    u8 field_5c;
} R6SceneStopObj;

typedef struct R6SceneInnerHolder {
    u8 pad_000[0x1c];
    GT_PTR32(R6SceneGlobalItem) inner;
} R6SceneInnerHolder;

typedef u32 (*GtFn_R6SceneVtbl2_slot_00)(void *, u32);
typedef u32 (*GtFn_R6SceneVtbl2_slot_04)(void *, u32);
typedef u32 (*GtFn_R6SceneVtbl2_slot_08)(void *, u32);
typedef u32 (*GtFn_R6SceneVtbl2_slot_0c)(void *, u32);
typedef u32 (*GtFn_R6SceneVtbl2_slot_10)(void *, u32);
typedef u32 (*GtFn_R6SceneVtbl2_slot_14)(void *, u32);
typedef u32 (*GtFn_R6SceneVtbl2_slot_18)(void *, u32);
typedef u32 (*GtFn_R6SceneVtbl2_slot_1c)(void *, u32);
typedef u32 (*GtFn_R6SceneVtbl2_slot_20)(void *, u32);
typedef u32 (*GtFn_R6SceneVtbl2_slot_24)(void *, u32);
typedef u32 (*GtFn_R6SceneVtbl2_slot_28)(void *, u32);
typedef u32 (*GtFn_R6SceneVtbl2_slot_2c)(void *, u32);
typedef u32 (*GtFn_R6SceneVtbl2_slot_30)(void *, u32, void *);
typedef u32 (*GtFn_R6SceneVtbl2_slot_34)(void *, u32);
typedef u32 (*GtFn_R6SceneVtbl2_slot_38)(void *, u32, void *, void *, void *, float, float, u32);
typedef u32 (*GtFn_R6SceneVtbl2_slot_3c)(void *, u32);
typedef struct R6SceneVtbl2 {
    GT_FNPTR32(GtFn_R6SceneVtbl2_slot_00) slot_00;
    GT_FNPTR32(GtFn_R6SceneVtbl2_slot_04) slot_04;
    GT_FNPTR32(GtFn_R6SceneVtbl2_slot_08) slot_08;
    GT_FNPTR32(GtFn_R6SceneVtbl2_slot_0c) slot_0c;
    GT_FNPTR32(GtFn_R6SceneVtbl2_slot_10) slot_10;
    GT_FNPTR32(GtFn_R6SceneVtbl2_slot_14) slot_14;
    GT_FNPTR32(GtFn_R6SceneVtbl2_slot_18) slot_18;
    GT_FNPTR32(GtFn_R6SceneVtbl2_slot_1c) slot_1c;
    GT_FNPTR32(GtFn_R6SceneVtbl2_slot_20) slot_20;
    GT_FNPTR32(GtFn_R6SceneVtbl2_slot_24) slot_24;
    GT_FNPTR32(GtFn_R6SceneVtbl2_slot_28) slot_28;
    GT_FNPTR32(GtFn_R6SceneVtbl2_slot_2c) slot_2c;
    GT_FNPTR32(GtFn_R6SceneVtbl2_slot_30) slot_30;
    GT_FNPTR32(GtFn_R6SceneVtbl2_slot_34) slot_34;
    GT_FNPTR32(GtFn_R6SceneVtbl2_slot_38) slot_38;
    GT_FNPTR32(GtFn_R6SceneVtbl2_slot_3c) slot_3c;
} R6SceneVtbl2;

typedef struct R6SceneItem2 {
    GT_PTR32(const R6SceneVtbl2) vtbl;
} R6SceneItem2;

typedef u32 (*GtFn_R6SceneVtbl4_slot_00)(void *, u32, u32, u32);
typedef u32 (*GtFn_R6SceneVtbl4_slot_04)(void *, u32, u32, u32);
typedef u32 (*GtFn_R6SceneVtbl4_slot_08)(void *, u32, u32, u32);
typedef u32 (*GtFn_R6SceneVtbl4_slot_0c)(void *, u32, u32, u32);
typedef u32 (*GtFn_R6SceneVtbl4_slot_10)(void *, u32, u32, u32);
typedef u32 (*GtFn_R6SceneVtbl4_slot_14)(void *, u32, u32, u32);
typedef u32 (*GtFn_R6SceneVtbl4_slot_18)(void *, u32, u32, u32);
typedef u32 (*GtFn_R6SceneVtbl4_slot_1c)(void *, u32, u32, u32);
typedef u32 (*GtFn_R6SceneVtbl4_slot_20)(void *, u32, u32, u32);
typedef u32 (*GtFn_R6SceneVtbl4_slot_24)(void *, u32, u32, u32);
typedef u32 (*GtFn_R6SceneVtbl4_slot_28)(void *, u32, u32, u32);
typedef u32 (*GtFn_R6SceneVtbl4_slot_2c)(void *, u32, u32, u32);
typedef u32 (*GtFn_R6SceneVtbl4_slot_30)(void *, u32, u32, u32);
typedef u32 (*GtFn_R6SceneVtbl4_slot_34)(void *, u32, u32, u32, void *, float);
typedef u32 (*GtFn_R6SceneVtbl4_slot_38)(void *, u32, u32, u32);
typedef u32 (*GtFn_R6SceneVtbl4_slot_3c)(void *, u32, u32, u32);
typedef u32 (*GtFn_R6SceneVtbl4_slot_40)(void *, u32, u32, u32);
typedef u32 (*GtFn_R6SceneVtbl4_slot_44)(void *, u32, u32, u32);
typedef u32 (*GtFn_R6SceneVtbl4_slot_48)(void *, u32, u32, u32);
typedef u32 (*GtFn_R6SceneVtbl4_slot_4c)(void *, u32, u32, u32);
typedef u32 (*GtFn_R6SceneVtbl4_slot_50)(void *, u32, u32, u32);
typedef u32 (*GtFn_R6SceneVtbl4_slot_54)(void *, u32, u32, u32);
typedef u32 (*GtFn_R6SceneVtbl4_slot_58)(void *, u32, u32, u32);
typedef u32 (*GtFn_R6SceneVtbl4_slot_5c)(void *, u32, u32, u32);
typedef u32 (*GtFn_R6SceneVtbl4_slot_60)(void *, u32, u32, u32);
typedef u32 (*GtFn_R6SceneVtbl4_slot_64)(void *, u32, u32, u32);
typedef u32 (*GtFn_R6SceneVtbl4_slot_68)(void *, u32, u32, u32);
typedef u32 (*GtFn_R6SceneVtbl4_slot_6c)(void *, u32, u32, u32);
typedef u32 (*GtFn_R6SceneVtbl4_slot_70)(void *, u32, u32, u32);
typedef u32 (*GtFn_R6SceneVtbl4_slot_74)(void *, void *, u32, u32, u32);
typedef struct R6SceneVtbl4 {
    GT_FNPTR32(GtFn_R6SceneVtbl4_slot_00) slot_00;
    GT_FNPTR32(GtFn_R6SceneVtbl4_slot_04) slot_04;
    GT_FNPTR32(GtFn_R6SceneVtbl4_slot_08) slot_08;
    GT_FNPTR32(GtFn_R6SceneVtbl4_slot_0c) slot_0c;
    GT_FNPTR32(GtFn_R6SceneVtbl4_slot_10) slot_10;
    GT_FNPTR32(GtFn_R6SceneVtbl4_slot_14) slot_14;
    GT_FNPTR32(GtFn_R6SceneVtbl4_slot_18) slot_18;
    GT_FNPTR32(GtFn_R6SceneVtbl4_slot_1c) slot_1c;
    GT_FNPTR32(GtFn_R6SceneVtbl4_slot_20) slot_20;
    GT_FNPTR32(GtFn_R6SceneVtbl4_slot_24) slot_24;
    GT_FNPTR32(GtFn_R6SceneVtbl4_slot_28) slot_28;
    GT_FNPTR32(GtFn_R6SceneVtbl4_slot_2c) slot_2c;
    GT_FNPTR32(GtFn_R6SceneVtbl4_slot_30) slot_30;
    GT_FNPTR32(GtFn_R6SceneVtbl4_slot_34) slot_34;
    GT_FNPTR32(GtFn_R6SceneVtbl4_slot_38) slot_38;
    GT_FNPTR32(GtFn_R6SceneVtbl4_slot_3c) slot_3c;
    GT_FNPTR32(GtFn_R6SceneVtbl4_slot_40) slot_40;
    GT_FNPTR32(GtFn_R6SceneVtbl4_slot_44) slot_44;
    GT_FNPTR32(GtFn_R6SceneVtbl4_slot_48) slot_48;
    GT_FNPTR32(GtFn_R6SceneVtbl4_slot_4c) slot_4c;
    GT_FNPTR32(GtFn_R6SceneVtbl4_slot_50) slot_50;
    GT_FNPTR32(GtFn_R6SceneVtbl4_slot_54) slot_54;
    GT_FNPTR32(GtFn_R6SceneVtbl4_slot_58) slot_58;
    GT_FNPTR32(GtFn_R6SceneVtbl4_slot_5c) slot_5c;
    GT_FNPTR32(GtFn_R6SceneVtbl4_slot_60) slot_60;
    GT_FNPTR32(GtFn_R6SceneVtbl4_slot_64) slot_64;
    GT_FNPTR32(GtFn_R6SceneVtbl4_slot_68) slot_68;
    GT_FNPTR32(GtFn_R6SceneVtbl4_slot_6c) slot_6c;
    GT_FNPTR32(GtFn_R6SceneVtbl4_slot_70) slot_70;
    GT_FNPTR32(GtFn_R6SceneVtbl4_slot_74) slot_74;
} R6SceneVtbl4;

typedef struct R6SceneVtbl4Obj {
    GT_PTR32(const R6SceneVtbl4) vtbl;
    u32 field_04;
    u32 field_08;
} R6SceneVtbl4Obj;


typedef struct R6SceneItem4 {
    GT_PTR32(const R6SceneVtbl4) vtbl;
} R6SceneItem4;

typedef struct R6SceneDispatchObj {
    u8 pad_000[0x38];
    GT_PTR32(R6SceneItem4) object;
} R6SceneDispatchObj;

typedef struct R6SceneScanEntry {
    s16 field_00;
    u8 pad_002[10];
} R6SceneScanEntry;

typedef struct R6SceneScanObj {
    u8 pad_000[0x20];
    R6SceneScanEntry entry[4];
} R6SceneScanObj;

typedef struct R6SceneRingNode {
    GT_PTR32(struct R6SceneRingNode) field_00;
    GT_PTR32(struct R6SceneRingNode) field_04;
    u32 index;
    u32 field_0c;
} R6SceneRingNode;

typedef struct R6SceneShift228 {
    u8 pad_000[0x228];
    u32 field_228;
} R6SceneShift228;

#if __SIZEOF_POINTER__ == 4
_Static_assert(__builtin_offsetof(R6SceneSoundChannel, field_10) == 0x10, "sound 10");
_Static_assert(__builtin_offsetof(R6SceneCallbackCall, fn) == 0x0c, "cb fn");
_Static_assert(__builtin_offsetof(R6SceneCallbackCall, field_10) == 0x10, "cb 10");
_Static_assert(__builtin_offsetof(R6SceneMemberFn, fn) == 0x34, "member fn 34");
_Static_assert(__builtin_offsetof(R6SceneStopObj, field_44) == 0x44, "stop 44");
_Static_assert(__builtin_offsetof(R6SceneStopObj, field_5c) == 0x5c, "stop 5c");
_Static_assert(__builtin_offsetof(R6SceneInnerHolder, inner) == 0x1c, "inner 1c");
_Static_assert(__builtin_offsetof(R6SceneVtbl2, slot_3c) == 0x3c, "vtbl2 3c");
_Static_assert(__builtin_offsetof(R6SceneVtbl4, slot_34) == 0x34, "vtbl4 34");
_Static_assert(__builtin_offsetof(R6SceneVtbl4, slot_74) == 0x74, "vtbl4 74");
_Static_assert(__builtin_offsetof(R6SceneDispatchObj, object) == 0x38, "dispatch 38");
_Static_assert(__builtin_offsetof(R6SceneScanObj, entry) == 0x20, "scan 20");
_Static_assert(sizeof(R6SceneScanEntry) == 0x0c, "scan stride");
_Static_assert(sizeof(R6SceneRingNode) == 0x10, "ring node size");
_Static_assert(__builtin_offsetof(R6SceneShift228, field_228) == 0x228, "shift 228");
#endif

extern const u8 r6_scene_table_0048ebc0[];
extern void r6_scene_fn_0032a9f8(void);
extern void r6_scene_sound_apply_002d1658(R6SceneSoundChannel *self, u32 flag);
extern int r6_scene_alloc_packet_0030b780(u32 a, u32 b, u32 c, u32 kind);
void r6_scene_release_sound_global(void);
void r6_scene_sound_chain_reset(R6SceneSoundChannel *self);
int r6_scene_service_job_2(u32 a, u32 b, u32 c);
int r6_scene_service_job_3(u32 a, u32 b, u32 c);
u32 r6_scene_code_class(u32 code);
int r6_scene_field228_shift16(R6SceneShift228 *self);
void r6_scene_callback_call(R6SceneCallbackCall *cb);
void r6_scene_member_fn_34(R6SceneMemberFn *self);
void r6_scene_member_fn_34_twice(R6SceneMemberFn *self);
u32 r6_scene_virtual_38_zero(R6SceneItem2 *self, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, u32 value8);
u32 r6_scene_clear_pair_call_34(R6SceneVtbl4Obj *self, float fvalue2);
u32 r6_scene_scan_four_halves(R6SceneScanObj *self);
u32 r6_scene_virtual64_then_jump1c(R6SceneGlobalItem *self, u32 value2, u32 value3, u32 value4);
u32 r6_scene_virtual30_guarded(void *unused, R6SceneItem2 *obj, u32 arg);
u32 r6_scene_sub_virtual74(R6SceneDispatchObj *self, u32 a, u32 b);
void r6_scene_virtual8_then_10(R6SceneGlobalItem *self);
void r6_scene_virtual8_then_14(R6SceneGlobalItem *self);
void r6_scene_virtual18_then_0c(R6SceneGlobalItem *self);
void r6_scene_active_clear(R6SceneStopObj *self, u32 value2, u32 value3, u32 value4, float fvalue5, u32 value6, u32 value7);
void r6_scene_remap_bytes(u8 *dst, const u8 *src, u32 count);
void r6_scene_str_copy(char *dst, const char *src, s32 count);
void r6_scene_ring_nodes_append(R6SceneRingNode *list, R6SceneRingNode *node, s32 count, u32 stride_bytes);
u32 r6_scene_inner_virtual24(R6SceneInnerHolder *self);
u32 r6_scene_has_wildcard(const char *text);

/* Batch 3 supporting layouts. */
typedef struct R6SceneChainNode {
    u32 field_00;
    GT_PTR32(struct R6SceneChainNode) next;
    s32 value;
} R6SceneChainNode;

typedef struct R6SceneChainHolder {
    u8 pad_000[4];
    GT_PTR32(R6SceneChainNode) head;
} R6SceneChainHolder;

typedef struct R6SceneChainHolder18 {
    u8 pad_000[0x18];
    GT_PTR32(R6SceneChainNode) head;
} R6SceneChainHolder18;

typedef struct R6SceneEntry16 {
    u32 field_00;
    float field_04;
    u32 field_08;
    u32 field_0c;
} R6SceneEntry16;

typedef struct R6SceneScanTable16 {
    R6SceneEntry16 entry[32];
} R6SceneScanTable16;

typedef struct R6SceneBigEntry {
    u32 field_00;
    u32 id_be;
    u32 value_be;
    u32 field_0c;
} R6SceneBigEntry;

typedef struct R6SceneBigTable {
    u8 pad_000[0x0c];
    u32 count_be;
    u8 pad_010[0x10];
    R6SceneBigEntry entry[1];
} R6SceneBigTable;

typedef struct R6SceneBigHolder {
    u8 pad_000[4];
    GT_PTR32(R6SceneBigTable) table;
} R6SceneBigHolder;

typedef void (*GtFn_R6SceneHandlerSlot_fn)(u32);
typedef struct R6SceneHandlerSlot {
    GT_FNPTR32(GtFn_R6SceneHandlerSlot_fn) fn;
    u32 arg;
} R6SceneHandlerSlot;

typedef u32 (*GtFn_R6SceneVtblBig_slot_00)(void *);
typedef u32 (*GtFn_R6SceneVtblBig_slot_04)(void *);
typedef u32 (*GtFn_R6SceneVtblBig_slot_08)(void *);
typedef u32 (*GtFn_R6SceneVtblBig_slot_0c)(void *);
typedef u32 (*GtFn_R6SceneVtblBig_slot_10)(void *);
typedef u32 (*GtFn_R6SceneVtblBig_slot_14)(void *);
typedef u32 (*GtFn_R6SceneVtblBig_slot_18)(void *);
typedef u32 (*GtFn_R6SceneVtblBig_slot_1c)(void *);
typedef u32 (*GtFn_R6SceneVtblBig_slot_20)(void *);
typedef u32 (*GtFn_R6SceneVtblBig_slot_24)(void *);
typedef u32 (*GtFn_R6SceneVtblBig_slot_28)(void *);
typedef u32 (*GtFn_R6SceneVtblBig_slot_2c)(void *);
typedef u32 (*GtFn_R6SceneVtblBig_slot_30)(void *);
typedef u32 (*GtFn_R6SceneVtblBig_slot_34)(void *);
typedef u32 (*GtFn_R6SceneVtblBig_slot_38)(void *);
typedef u32 (*GtFn_R6SceneVtblBig_slot_3c)(void *);
typedef u32 (*GtFn_R6SceneVtblBig_slot_40)(void *);
typedef u32 (*GtFn_R6SceneVtblBig_slot_44)(void *);
typedef u32 (*GtFn_R6SceneVtblBig_slot_48)(void *);
typedef u32 (*GtFn_R6SceneVtblBig_slot_4c)(void *);
typedef u32 (*GtFn_R6SceneVtblBig_slot_50)(void *);
typedef u32 (*GtFn_R6SceneVtblBig_slot_54)(void *);
typedef u32 (*GtFn_R6SceneVtblBig_slot_58)(void *);
typedef u32 (*GtFn_R6SceneVtblBig_slot_5c)(void *);
typedef u32 (*GtFn_R6SceneVtblBig_slot_60)(void *);
typedef u32 (*GtFn_R6SceneVtblBig_slot_64)(void *);
typedef u32 (*GtFn_R6SceneVtblBig_slot_68)(void *);
typedef u32 (*GtFn_R6SceneVtblBig_slot_6c)(void *);
typedef u32 (*GtFn_R6SceneVtblBig_slot_70)(void *);
typedef u32 (*GtFn_R6SceneVtblBig_slot_74)(void *);
typedef u32 (*GtFn_R6SceneVtblBig_slot_78)(void *);
typedef u32 (*GtFn_R6SceneVtblBig_slot_7c)(void *);
typedef u32 (*GtFn_R6SceneVtblBig_slot_80)(void *);
typedef u32 (*GtFn_R6SceneVtblBig_slot_84)(void *);
typedef u32 (*GtFn_R6SceneVtblBig_slot_88)(void *);
typedef u32 (*GtFn_R6SceneVtblBig_slot_8c)(void *);
typedef u32 (*GtFn_R6SceneVtblBig_slot_90)(void *);
typedef u32 (*GtFn_R6SceneVtblBig_slot_94)(void *);
typedef u32 (*GtFn_R6SceneVtblBig_slot_98)(void *);
typedef u32 (*GtFn_R6SceneVtblBig_slot_9c)(void *);
typedef u32 (*GtFn_R6SceneVtblBig_slot_a0)(void *);
typedef u32 (*GtFn_R6SceneVtblBig_slot_a4)(void *);
typedef u32 (*GtFn_R6SceneVtblBig_slot_a8)(void *);
typedef u32 (*GtFn_R6SceneVtblBig_slot_ac)(void *);
typedef u32 (*GtFn_R6SceneVtblBig_slot_b0)(void *);
typedef u32 (*GtFn_R6SceneVtblBig_slot_b4)(void *);
typedef u32 (*GtFn_R6SceneVtblBig_slot_b8)(void *);
typedef u32 (*GtFn_R6SceneVtblBig_slot_bc)(void *);
typedef u32 (*GtFn_R6SceneVtblBig_slot_c0)(void *);
typedef u32 (*GtFn_R6SceneVtblBig_slot_c4)(void *);
typedef u32 (*GtFn_R6SceneVtblBig_slot_c8)(void *);
typedef u32 (*GtFn_R6SceneVtblBig_slot_cc)(void *);
typedef u32 (*GtFn_R6SceneVtblBig_slot_d0)(void *);
typedef u32 (*GtFn_R6SceneVtblBig_slot_d4)(void *);
typedef u32 (*GtFn_R6SceneVtblBig_slot_d8)(void *);
typedef struct R6SceneVtblBig {
    GT_FNPTR32(GtFn_R6SceneVtblBig_slot_00) slot_00;
    GT_FNPTR32(GtFn_R6SceneVtblBig_slot_04) slot_04;
    GT_FNPTR32(GtFn_R6SceneVtblBig_slot_08) slot_08;
    GT_FNPTR32(GtFn_R6SceneVtblBig_slot_0c) slot_0c;
    GT_FNPTR32(GtFn_R6SceneVtblBig_slot_10) slot_10;
    GT_FNPTR32(GtFn_R6SceneVtblBig_slot_14) slot_14;
    GT_FNPTR32(GtFn_R6SceneVtblBig_slot_18) slot_18;
    GT_FNPTR32(GtFn_R6SceneVtblBig_slot_1c) slot_1c;
    GT_FNPTR32(GtFn_R6SceneVtblBig_slot_20) slot_20;
    GT_FNPTR32(GtFn_R6SceneVtblBig_slot_24) slot_24;
    GT_FNPTR32(GtFn_R6SceneVtblBig_slot_28) slot_28;
    GT_FNPTR32(GtFn_R6SceneVtblBig_slot_2c) slot_2c;
    GT_FNPTR32(GtFn_R6SceneVtblBig_slot_30) slot_30;
    GT_FNPTR32(GtFn_R6SceneVtblBig_slot_34) slot_34;
    GT_FNPTR32(GtFn_R6SceneVtblBig_slot_38) slot_38;
    GT_FNPTR32(GtFn_R6SceneVtblBig_slot_3c) slot_3c;
    GT_FNPTR32(GtFn_R6SceneVtblBig_slot_40) slot_40;
    GT_FNPTR32(GtFn_R6SceneVtblBig_slot_44) slot_44;
    GT_FNPTR32(GtFn_R6SceneVtblBig_slot_48) slot_48;
    GT_FNPTR32(GtFn_R6SceneVtblBig_slot_4c) slot_4c;
    GT_FNPTR32(GtFn_R6SceneVtblBig_slot_50) slot_50;
    GT_FNPTR32(GtFn_R6SceneVtblBig_slot_54) slot_54;
    GT_FNPTR32(GtFn_R6SceneVtblBig_slot_58) slot_58;
    GT_FNPTR32(GtFn_R6SceneVtblBig_slot_5c) slot_5c;
    GT_FNPTR32(GtFn_R6SceneVtblBig_slot_60) slot_60;
    GT_FNPTR32(GtFn_R6SceneVtblBig_slot_64) slot_64;
    GT_FNPTR32(GtFn_R6SceneVtblBig_slot_68) slot_68;
    GT_FNPTR32(GtFn_R6SceneVtblBig_slot_6c) slot_6c;
    GT_FNPTR32(GtFn_R6SceneVtblBig_slot_70) slot_70;
    GT_FNPTR32(GtFn_R6SceneVtblBig_slot_74) slot_74;
    GT_FNPTR32(GtFn_R6SceneVtblBig_slot_78) slot_78;
    GT_FNPTR32(GtFn_R6SceneVtblBig_slot_7c) slot_7c;
    GT_FNPTR32(GtFn_R6SceneVtblBig_slot_80) slot_80;
    GT_FNPTR32(GtFn_R6SceneVtblBig_slot_84) slot_84;
    GT_FNPTR32(GtFn_R6SceneVtblBig_slot_88) slot_88;
    GT_FNPTR32(GtFn_R6SceneVtblBig_slot_8c) slot_8c;
    GT_FNPTR32(GtFn_R6SceneVtblBig_slot_90) slot_90;
    GT_FNPTR32(GtFn_R6SceneVtblBig_slot_94) slot_94;
    GT_FNPTR32(GtFn_R6SceneVtblBig_slot_98) slot_98;
    GT_FNPTR32(GtFn_R6SceneVtblBig_slot_9c) slot_9c;
    GT_FNPTR32(GtFn_R6SceneVtblBig_slot_a0) slot_a0;
    GT_FNPTR32(GtFn_R6SceneVtblBig_slot_a4) slot_a4;
    GT_FNPTR32(GtFn_R6SceneVtblBig_slot_a8) slot_a8;
    GT_FNPTR32(GtFn_R6SceneVtblBig_slot_ac) slot_ac;
    GT_FNPTR32(GtFn_R6SceneVtblBig_slot_b0) slot_b0;
    GT_FNPTR32(GtFn_R6SceneVtblBig_slot_b4) slot_b4;
    GT_FNPTR32(GtFn_R6SceneVtblBig_slot_b8) slot_b8;
    GT_FNPTR32(GtFn_R6SceneVtblBig_slot_bc) slot_bc;
    GT_FNPTR32(GtFn_R6SceneVtblBig_slot_c0) slot_c0;
    GT_FNPTR32(GtFn_R6SceneVtblBig_slot_c4) slot_c4;
    GT_FNPTR32(GtFn_R6SceneVtblBig_slot_c8) slot_c8;
    GT_FNPTR32(GtFn_R6SceneVtblBig_slot_cc) slot_cc;
    GT_FNPTR32(GtFn_R6SceneVtblBig_slot_d0) slot_d0;
    GT_FNPTR32(GtFn_R6SceneVtblBig_slot_d4) slot_d4;
    GT_FNPTR32(GtFn_R6SceneVtblBig_slot_d8) slot_d8;
} R6SceneVtblBig;

typedef struct R6SceneBigDispatchObj {
    GT_PTR32(const R6SceneVtblBig) vtbl;
    u32 field_04;
    u32 field_08;
    u32 field_0c;
    u32 field_10;
    u32 field_14;
    u32 field_18;
    u32 field_1c;
    u32 field_20;
    u32 field_24;
    u32 field_28;
    R6SceneHandlerSlot slot[16];
} R6SceneBigDispatchObj;

typedef struct R6ScenePairInitObj {
    GT_PTR32(const void) vtbl;
    u32 field_04[10];
    R6SceneHandlerSlot slot[16];
    u8 field_ac;
} R6ScenePairInitObj;

typedef struct R6SceneCellOwner {
    u32 field_00;
    GT_PTR32(struct R6SceneReleaseMember) member;
} R6SceneCellOwner;

typedef void (*GtFn_R6SceneReleaseMemberVtbl_destroy)(void *, u32);
typedef struct R6SceneReleaseMemberVtbl {
    GT_FNPTR32(GtFn_R6SceneReleaseMemberVtbl_destroy) destroy;
} R6SceneReleaseMemberVtbl;

typedef struct R6SceneReleaseMember {
    GT_PTR32(const R6SceneReleaseMemberVtbl) vtbl;
} R6SceneReleaseMember;

typedef void (*GtFn_R6SceneVtblCall14_slot_14)(void *, void *, void *, void *, void *, float);
typedef struct R6SceneVtblCall14 {
    GT_PTR32(const void) reserved[5];
    GT_FNPTR32(GtFn_R6SceneVtblCall14_slot_14) slot_14;
} R6SceneVtblCall14;

typedef struct R6ScenePairItem {
    GT_PTR32(const R6SceneVtblCall14) vtbl;
} R6ScenePairItem;

typedef struct R6ScenePairHolder {
    u32 field_00;
    GT_PTR32(R6ScenePairItem) field_04;
    GT_PTR32(R6ScenePairItem) field_08;
} R6ScenePairHolder;

typedef struct R6SceneThreeWordResult {
    u32 word_00;
    u32 word_04;
    u32 word_08;
} R6SceneThreeWordResult;

typedef struct R6SceneMaskBlock {
    u16 field[13];
} R6SceneMaskBlock;

typedef struct R6SceneRecordSetup {
    u8 pad_000[4];
    u16 field_04;
    u8 pad_006[2];
    GT_PTR32(const float) source;
    u16 field_0c;
    u16 field_0e;
    u32 field_10;
    u16 field_14;
    u8 field_16;
    u8 field_17;
} R6SceneRecordSetup;

#if __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(R6SceneChainNode) == 0x0c, "chain node");
_Static_assert(__builtin_offsetof(R6SceneChainNode, value) == 8, "chain value");
_Static_assert(__builtin_offsetof(R6SceneChainHolder, head) == 4, "chain holder 4");
_Static_assert(__builtin_offsetof(R6SceneChainHolder18, head) == 0x18, "chain holder 18");
_Static_assert(sizeof(R6SceneEntry16) == 0x10, "entry16");
_Static_assert(__builtin_offsetof(R6SceneScanTable16, entry[31].field_0c) == 0x1fc, "scan count");
_Static_assert(__builtin_offsetof(R6SceneBigTable, count_be) == 0x0c, "big count");
_Static_assert(__builtin_offsetof(R6SceneBigTable, entry) == 0x20, "big entry");
_Static_assert(__builtin_offsetof(R6SceneBigHolder, table) == 4, "big holder");
_Static_assert(__builtin_offsetof(R6SceneVtblBig, slot_d8) == 0xd8, "vtblbig d8");
_Static_assert(__builtin_offsetof(R6SceneBigDispatchObj, slot) == 0x2c, "bigdispatch slot");
_Static_assert(__builtin_offsetof(R6ScenePairInitObj, slot) == 0x2c, "pairinit slot");
_Static_assert(__builtin_offsetof(R6ScenePairInitObj, field_ac) == 0xac, "pairinit ac");
_Static_assert(__builtin_offsetof(R6SceneCellOwner, member) == 4, "cell owner member");
_Static_assert(__builtin_offsetof(R6SceneVtblCall14, slot_14) == 0x14, "vtblcall14");
_Static_assert(__builtin_offsetof(R6ScenePairHolder, field_08) == 8, "pair holder 8");
_Static_assert(sizeof(R6SceneThreeWordResult) == 0x0c, "three word result");
_Static_assert(sizeof(R6SceneMaskBlock) == 0x1a, "mask block");
_Static_assert(__builtin_offsetof(R6SceneRecordSetup, field_04) == 4, "recsetup 4");
_Static_assert(__builtin_offsetof(R6SceneRecordSetup, source) == 8, "recsetup 8");
_Static_assert(__builtin_offsetof(R6SceneRecordSetup, field_0c) == 0x0c, "recsetup c");
_Static_assert(__builtin_offsetof(R6SceneRecordSetup, field_14) == 0x14, "recsetup 14");
_Static_assert(__builtin_offsetof(R6SceneRecordSetup, field_17) == 0x17, "recsetup 17");
#endif

extern GT_PTR32(R6SceneChainNode) r6_scene_global_0053c638;
extern GT_PTR32(R6SceneChainNode) r6_scene_global_0053c67c;
extern GT_PTR32(R6SceneCellOwner) r6_scene_global_005433bc;
u32 r6_scene_chain_contains(R6SceneChainHolder18 *self, u32 wanted);
s32 r6_scene_chain_copy_638(GT_PTR32(R6SceneChainNode) *out);
s32 r6_scene_chain_copy_67c(GT_PTR32(R6SceneChainNode) *out);
s32 r6_scene_chain_collect(R6SceneChainHolder *head, s32 *out);
R6SceneEntry16 * r6_scene_min_entry16(R6SceneScanTable16 *self);
void r6_scene_copy_ten_words(u32 *dst, const u32 *src);
u32 r6_scene_big_lookup(R6SceneBigHolder *self, u32 key);
u32 r6_scene_virtual3c_then_60(R6SceneGlobalItem *self, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10);
u32 r6_scene_record_setup(R6SceneRecordSetup *self);
u32 r6_scene_try_virtuals_34_54(R6SceneGlobalItem *self, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6);
u32 r6_scene_try_virtuals_38_58(R6SceneGlobalItem *self, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, u32 value8);
u32 r6_scene_try_virtuals_3c_5c(R6SceneGlobalItem *self, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7);
void r6_scene_handler_table_call(R6SceneBigDispatchObj *self);
u32 r6_scene_dispatch_clear_pairs(R6SceneBigDispatchObj *self);
void r6_scene_dispatch_set_04_08(R6SceneBigDispatchObj *self, u32 a, u32 b);
void r6_scene_dispatch_set_0c_10(R6SceneBigDispatchObj *self, u32 a, u32 b);
void r6_scene_dispatch_set_14_18(R6SceneBigDispatchObj *self, u32 a, u32 b);
u32 r6_scene_dispatch_set_24_28(R6SceneBigDispatchObj *self, u32 a, u32 b);
void r6_scene_pair_init(R6ScenePairInitObj *self);
void r6_scene_cell_release(R6SceneCellOwner *self);
void r6_scene_cell_release_b(R6SceneCellOwner *self);
R6SceneThreeWordResult * r6_scene_virtual14_into(R6SceneThreeWordResult *out, R6ScenePairHolder *holder, u32 value3, u32 value4, u32 value5, float fvalue6);
void r6_scene_mask_merge(R6SceneMaskBlock *dst, const R6SceneMaskBlock *src);

typedef struct R6ScenePackedEntry {
    u32 key;
    u32 size;
} R6ScenePackedEntry;

typedef struct R6ScenePackedTable {
    u8 pad_000[8];
    u32 total_size;
    u8 pad_00c[4];
    u8 data[1];
} R6ScenePackedTable;

typedef struct R6SceneItem2List {
    u8 pad_000[4];
    GT_PTR32(GT_PTR32(R6SceneItem2)) begin;
    GT_PTR32(GT_PTR32(R6SceneItem2)) end;
} R6SceneItem2List;

typedef u32 (*GtFn_R6SceneVtbl3_slot_00)(void *, u32, u32);
typedef u32 (*GtFn_R6SceneVtbl3_slot_04)(void *, u32, u32);
typedef u32 (*GtFn_R6SceneVtbl3_slot_08)(void *, u32, u32);
typedef u32 (*GtFn_R6SceneVtbl3_slot_0c)(void *, u32, u32);
typedef u32 (*GtFn_R6SceneVtbl3_slot_10)(void *, u32, u32);
typedef u32 (*GtFn_R6SceneVtbl3_slot_14)(void *, u32, u32);
typedef struct R6SceneVtbl3 {
    GT_FNPTR32(GtFn_R6SceneVtbl3_slot_00) slot_00;
    GT_FNPTR32(GtFn_R6SceneVtbl3_slot_04) slot_04;
    GT_FNPTR32(GtFn_R6SceneVtbl3_slot_08) slot_08;
    GT_FNPTR32(GtFn_R6SceneVtbl3_slot_0c) slot_0c;
    GT_FNPTR32(GtFn_R6SceneVtbl3_slot_10) slot_10;
    GT_FNPTR32(GtFn_R6SceneVtbl3_slot_14) slot_14;
} R6SceneVtbl3;

typedef struct R6SceneItem3 {
    GT_PTR32(const R6SceneVtbl3) vtbl;
} R6SceneItem3;

typedef struct R6SceneItem3List {
    u8 pad_000[4];
    GT_PTR32(GT_PTR32(R6SceneItem3)) begin;
    GT_PTR32(GT_PTR32(R6SceneItem3)) end;
} R6SceneItem3List;

typedef u32 (*GtFn_R6SceneVtblPtr2_slot_00)(void *, void *);
typedef u32 (*GtFn_R6SceneVtblPtr2_slot_04)(void *, void *);
typedef u32 (*GtFn_R6SceneVtblPtr2_slot_08)(void *, void *);
typedef u32 (*GtFn_R6SceneVtblPtr2_slot_0c)(void *, void *);
typedef u32 (*GtFn_R6SceneVtblPtr2_slot_10)(void *, void *);
typedef u32 (*GtFn_R6SceneVtblPtr2_slot_14)(void *, void *);
typedef u32 (*GtFn_R6SceneVtblPtr2_slot_18)(void *, void *);
typedef u32 (*GtFn_R6SceneVtblPtr2_slot_1c)(void *, void *);
typedef u32 (*GtFn_R6SceneVtblPtr2_slot_20)(void *, void *);
typedef u32 (*GtFn_R6SceneVtblPtr2_slot_24)(void *, void *);
typedef u32 (*GtFn_R6SceneVtblPtr2_slot_28)(void *, void *);
typedef u32 (*GtFn_R6SceneVtblPtr2_slot_2c)(void *, void *);
typedef u32 (*GtFn_R6SceneVtblPtr2_slot_30)(void *, void *);
typedef u32 (*GtFn_R6SceneVtblPtr2_slot_34)(void *, void *);
typedef struct R6SceneVtblPtr2 {
    GT_FNPTR32(GtFn_R6SceneVtblPtr2_slot_00) slot_00;
    GT_FNPTR32(GtFn_R6SceneVtblPtr2_slot_04) slot_04;
    GT_FNPTR32(GtFn_R6SceneVtblPtr2_slot_08) slot_08;
    GT_FNPTR32(GtFn_R6SceneVtblPtr2_slot_0c) slot_0c;
    GT_FNPTR32(GtFn_R6SceneVtblPtr2_slot_10) slot_10;
    GT_FNPTR32(GtFn_R6SceneVtblPtr2_slot_14) slot_14;
    GT_FNPTR32(GtFn_R6SceneVtblPtr2_slot_18) slot_18;
    GT_FNPTR32(GtFn_R6SceneVtblPtr2_slot_1c) slot_1c;
    GT_FNPTR32(GtFn_R6SceneVtblPtr2_slot_20) slot_20;
    GT_FNPTR32(GtFn_R6SceneVtblPtr2_slot_24) slot_24;
    GT_FNPTR32(GtFn_R6SceneVtblPtr2_slot_28) slot_28;
    GT_FNPTR32(GtFn_R6SceneVtblPtr2_slot_2c) slot_2c;
    GT_FNPTR32(GtFn_R6SceneVtblPtr2_slot_30) slot_30;
    GT_FNPTR32(GtFn_R6SceneVtblPtr2_slot_34) slot_34;
} R6SceneVtblPtr2;

typedef struct R6ScenePointerItem {
    GT_PTR32(const R6SceneVtblPtr2) vtbl;
} R6ScenePointerItem;

typedef struct R6ScenePointerListA8 {
    u8 pad_000[0xa8];
    GT_PTR32(GT_PTR32(R6ScenePointerItem)) begin;
    GT_PTR32(GT_PTR32(R6ScenePointerItem)) end;
} R6ScenePointerListA8;

typedef struct R6SceneDispatchNode {
    GT_PTR32(R6ScenePointerItem) object;
    u32 field_04;
    GT_PTR32(struct R6SceneDispatchNode) next;
} R6SceneDispatchNode;

typedef u32 (*GtFn_R6SceneVtblDispatchEnd_slot_d4)(void *);
typedef void (*GtFn_R6SceneVtblDispatchEnd_slot_d8)(void *, u32);
typedef struct R6SceneVtblDispatchEnd {
    u32 reserved[0x35];
    GT_FNPTR32(GtFn_R6SceneVtblDispatchEnd_slot_d4) slot_d4;
    GT_FNPTR32(GtFn_R6SceneVtblDispatchEnd_slot_d8) slot_d8;
} R6SceneVtblDispatchEnd;

typedef struct R6SceneDispatchEndObj {
    GT_PTR32(const R6SceneVtblDispatchEnd) vtbl;
    u32 field_04;
    u32 field_08;
    u32 field_0c;
    u32 field_10;
    u32 field_14;
    u32 field_18;
    u32 field_1c;
    u32 field_20;
    u32 field_24;
    u32 field_28;
    R6SceneHandlerSlot slot[16];
} R6SceneDispatchEndObj;

typedef struct R6SceneChannel {
    u8 pad_000[4];
    u32 field_04;
    u32 field_08;
    u32 field_0c;
} R6SceneChannel;

typedef struct R6SceneChannelRef {
    GT_PTR32(R6SceneChannel) channel;
    u8 pad_004[0x10];
} R6SceneChannelRef;

typedef struct R6SceneChannelOwner {
    u8 pad_000[4];
    u32 field_04;
    u32 field_08;
    u32 field_0c;
    u32 field_10;
    u32 field_14;
    R6SceneChannelRef ref[32];
    s32 count;
} R6SceneChannelOwner;

typedef struct R6SceneChannelHolder {
    u8 pad_000[4];
    GT_PTR32(R6SceneChannelOwner) owner;
} R6SceneChannelHolder;

typedef struct R6SceneBEItem {
    u32 word_be;
    u8 pad_004[0x0c];
} R6SceneBEItem;

typedef struct R6SceneBEList {
    u8 pad_000[0x0c];
    u32 count_be;
    u8 pad_010[0x14];
    R6SceneBEItem item[1];
} R6SceneBEList;

typedef struct R6ScenePairRecordObj {
    GT_PTR32(const R6SceneVtbl2) vtbl;
    u32 field_04;
    u8 record0_tag;
    u8 pad_009[7];
    u8 record1_prefix[8];
    u8 record1_tag;
} R6ScenePairRecordObj;

typedef struct R6SceneFilterNode {
    u8 pad_000[4];
    GT_PTR32(struct R6SceneFilterNode) next;
    s32 value;
    u8 pad_00c[6];
    s16 field_12;
    u8 pad_014[0x0c];
    s16 field_20;
    u8 pad_022[0x69];
    u8 field_8b;
    u8 pad_08c[0x5d];
    s8 field_e9;
} R6SceneFilterNode;

typedef void (*GtFn_R6SceneScaleVtblSlot34_slot_34)(void *, u32, u32, u32, u32, float, float, float, float);
typedef struct R6SceneScaleVtblSlot34 {
    u32 reserved[13];
    GT_FNPTR32(GtFn_R6SceneScaleVtblSlot34_slot_34) slot_34;
} R6SceneScaleVtblSlot34;

typedef struct R6SceneScaleTarget {
    GT_PTR32(const R6SceneScaleVtblSlot34) vtbl;
    u32 field_04;
    u32 field_08;
} R6SceneScaleTarget;

typedef struct R6SceneScalePair {
    GT_PTR32(R6SceneScaleTarget) object;
    u8 pad_004[0x10];
    s32 field_14;
    s32 field_18;
} R6SceneScalePair;

typedef struct R6SceneRotateEntry {
    u8 pad_000[6];
    s16 field_06;
    u8 pad_008[0x12];
    s16 field_1a;
    u8 pad_01c[0x48];
    u8 field_64;
    u8 field_65;
    u8 pad_066[0x16];
} R6SceneRotateEntry;

#if __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(R6ScenePackedEntry) == 8, "packed entry");
_Static_assert(__builtin_offsetof(R6ScenePackedTable, total_size) == 8, "packed total");
_Static_assert(__builtin_offsetof(R6ScenePackedTable, data) == 0x10, "packed data");
_Static_assert(__builtin_offsetof(R6SceneItem2List, end) == 8, "item2list end");
_Static_assert(__builtin_offsetof(R6SceneVtbl3, slot_0c) == 0x0c, "vtbl3 0c");
_Static_assert(__builtin_offsetof(R6SceneItem3List, end) == 8, "item3list end");
_Static_assert(__builtin_offsetof(R6SceneVtblPtr2, slot_34) == 0x34, "vtblptr2 34");
_Static_assert(__builtin_offsetof(R6ScenePointerListA8, end) == 0xac, "pointer list ac");
_Static_assert(__builtin_offsetof(R6SceneDispatchNode, next) == 8, "dispatch node next");
_Static_assert(__builtin_offsetof(R6SceneVtblDispatchEnd, slot_d4) == 0xd4, "vtblend d4");
_Static_assert(__builtin_offsetof(R6SceneVtblDispatchEnd, slot_d8) == 0xd8, "vtblend d8");
_Static_assert(__builtin_offsetof(R6SceneDispatchEndObj, slot) == 0x2c, "vtblend slot");
_Static_assert(sizeof(R6SceneChannel) == 0x10, "channel");
_Static_assert(sizeof(R6SceneChannelRef) == 0x14, "channel ref");
_Static_assert(__builtin_offsetof(R6SceneChannelOwner, ref) == 0x18, "channel refs");
_Static_assert(__builtin_offsetof(R6SceneChannelOwner, count) == 0x298, "channel count");
_Static_assert(__builtin_offsetof(R6SceneBEList, item) == 0x24, "be item");
_Static_assert(__builtin_offsetof(R6ScenePairRecordObj, record0_tag) == 8, "pair rec 8");
_Static_assert(__builtin_offsetof(R6ScenePairRecordObj, record1_tag) == 0x18, "pair rec 18");
_Static_assert(__builtin_offsetof(R6SceneFilterNode, field_12) == 0x12, "filter 12");
_Static_assert(__builtin_offsetof(R6SceneFilterNode, field_20) == 0x20, "filter 20");
_Static_assert(__builtin_offsetof(R6SceneFilterNode, field_8b) == 0x8b, "filter 8b");
_Static_assert(__builtin_offsetof(R6SceneFilterNode, field_e9) == 0xe9, "filter e9");
_Static_assert(__builtin_offsetof(R6SceneScaleVtblSlot34, slot_34) == 0x34, "scale slot 34");
_Static_assert(__builtin_offsetof(R6SceneScalePair, field_18) == 0x18, "scale pair 18");
_Static_assert(sizeof(R6SceneRotateEntry) == 0x7c, "rotate entry");
_Static_assert(__builtin_offsetof(R6SceneRotateEntry, field_1a) == 0x1a, "rotate 1a");
_Static_assert(__builtin_offsetof(R6SceneRotateEntry, field_64) == 0x64, "rotate 64");
#endif

extern GT_PTR32(R6SceneDispatchNode) r6_scene_global_00543460;
extern u32 r6_scene_global_00543498;
extern u8 r6_scene_global_00543495;
extern GT_PTR32(R6SceneFilterNode) r6_scene_filter_0053c67c;
void * r6_scene_packed_find(R6ScenePackedTable *table, u32 key, u32 *out_size);
void r6_scene_item2_list_call08(R6SceneItem2List *self, u32 arg);
void r6_scene_pointer_list_call0c(R6ScenePointerListA8 *self);
u32 r6_scene_size_class_pow2(s32 count);
void r6_scene_dispatch_walk(void);
u32 r6_scene_str_equal(const char *a, const char *b);
void r6_scene_dispatch_clear_value(R6SceneDispatchEndObj *self, void (*value)(u32 arg));
void r6_scene_mask_merge_both(R6SceneMaskBlock *dst, const R6SceneMaskBlock *src);
void r6_scene_channel_reset(R6SceneChannelHolder *self);
void r6_scene_item3_list_call10(R6SceneItem3List *self, u32 a, u32 b);
void r6_scene_item3_list_call0c(R6SceneItem3List *self, u32 a, u32 b);
void r6_scene_be_list_call(R6SceneBEList *self, void (*callback)(u32 value));
void r6_scene_be_list_call_b(R6SceneBEList *self, void (*callback)(u32 value));
void r6_scene_pair_records_fill(R6ScenePairRecordObj *self);
s32 r6_scene_chain_filter(GT_PTR32(R6SceneFilterNode) *out, u32 wanted);
void r6_scene_scale_pair_dispatch(float y_scale, float x_scale, R6SceneScalePair *self);
u32 r6_scene_decode_varint(GT_PTR32(const u8) *input);
void r6_scene_rotate_chain(R6SceneRotateEntry *base);

typedef struct R6SceneCopyBlock {
    u32 word_00;
    u32 word_04;
    u32 word_08;
    u32 word_0c;
} R6SceneCopyBlock;

typedef struct R6SceneCopyObj {
    u8 pad_000[0xe4];
    R6SceneCopyBlock block[12];
} R6SceneCopyObj;

typedef struct R6SceneWords9 {
    u32 word[9];
} R6SceneWords9;

typedef struct R6SceneChain54Entry {
    u8 pad_000[0x51];
    u8 field_51;
    s16 field_52;
} R6SceneChain54Entry;

typedef struct R6SceneChain54Source {
    u8 pad_000[4];
    s16 index;
} R6SceneChain54Source;

typedef struct R6SceneChain54Table {
    u8 pad_000[0x60];
    GT_PTR32(R6SceneChain54Entry) base;
} R6SceneChain54Table;

typedef struct R6SceneCallEntry {
    u16 field_00;
    u16 field_02;
    u16 field_04;
    u16 field_06;
} R6SceneCallEntry;

typedef struct R6SceneHandlerSource {
    u8 pad_000[0x1e];
    u16 count;
    u8 pad_020[0x38];
    GT_PTR32(R6SceneCallEntry) entries;
} R6SceneHandlerSource;

typedef void (*GtFn_R6SceneCallTargets_handlers)(u32 *, u32);
typedef struct R6SceneCallTargets {
    u8 pad_000[0x10];
    GT_PTR32(u32) values;
    GT_PTR32(u32) handlers;
} R6SceneCallTargets;

typedef struct R6SceneNode8 {
    u16 field_00;
    u16 field_02;
    u16 field_04;
    s16 field_06;
} R6SceneNode8;

typedef struct R6SceneChainRootE2 {
    u8 pad_000[0xe2];
    u16 field_e2;
    u8 pad_0e4[8];
    s16 index;
} R6SceneChainRootE2;

typedef struct R6SceneChainTable44 {
    u8 pad_000[0x44];
    GT_PTR32(R6SceneNode8) base;
} R6SceneChainTable44;

typedef struct R6SceneRowF0 {
    u8 pad_000[0xec];
    s16 field_ec;
    u8 pad_0ee[2];
} R6SceneRowF0;

typedef struct R6SceneLookupObj {
    GT_PTR32(R6SceneRowF0) rows;
    u8 pad_004[0x40];
    GT_PTR32(R6SceneNode8) nodes;
} R6SceneLookupObj;

typedef u32 (*GtFn_R6ScenePoseVtbl_slot_08)(void *, void *, void *, void *, u32);
typedef struct R6ScenePoseVtbl {
    u32 reserved[2];
    GT_FNPTR32(GtFn_R6ScenePoseVtbl_slot_08) slot_08;
} R6ScenePoseVtbl;

typedef struct R6ScenePoseCaller {
    GT_PTR32(const R6ScenePoseVtbl) vtbl;
} R6ScenePoseCaller;

typedef struct R6ScenePoseRecord {
    u8 pad_000[0x20];
    R6SceneVec3F field_20;
    u8 pad_02c[0x84];
    R6SceneVec3F field_b0;
    u8 pad_0bc[0x14];
    u32 field_d0;
    u8 pad_0d4[0x0e];
    u16 field_e2;
} R6ScenePoseRecord;

#if __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(R6SceneCopyBlock) == 0x10, "copy block");
_Static_assert(__builtin_offsetof(R6SceneCopyObj, block) == 0xe4, "copy block at e4");
_Static_assert(sizeof(R6SceneWords9) == 0x24, "words9");
_Static_assert(sizeof(R6SceneChain54Entry) == 0x54, "chain54 entry");
_Static_assert(__builtin_offsetof(R6SceneChain54Entry, field_51) == 0x51, "chain54 51");
_Static_assert(__builtin_offsetof(R6SceneChain54Entry, field_52) == 0x52, "chain54 52");
_Static_assert(__builtin_offsetof(R6SceneChain54Table, base) == 0x60, "chain54 base");
_Static_assert(sizeof(R6SceneCallEntry) == 8, "call entry");
_Static_assert(__builtin_offsetof(R6SceneHandlerSource, entries) == 0x58, "handler entries");
_Static_assert(__builtin_offsetof(R6SceneCallTargets, handlers) == 0x14, "target handlers");
_Static_assert(sizeof(R6SceneNode8) == 8, "node8");
_Static_assert(__builtin_offsetof(R6SceneChainRootE2, field_e2) == 0xe2, "root e2");
_Static_assert(__builtin_offsetof(R6SceneChainRootE2, index) == 0xec, "root ec");
_Static_assert(__builtin_offsetof(R6SceneChainTable44, base) == 0x44, "chain44 base");
_Static_assert(sizeof(R6SceneRowF0) == 0xf0, "row f0");
_Static_assert(__builtin_offsetof(R6SceneRowF0, field_ec) == 0xec, "row ec");
_Static_assert(__builtin_offsetof(R6SceneLookupObj, nodes) == 0x44, "lookup nodes");
_Static_assert(__builtin_offsetof(R6ScenePoseVtbl, slot_08) == 8, "pose vtbl 8");
_Static_assert(__builtin_offsetof(R6ScenePoseRecord, field_20) == 0x20, "pose 20");
_Static_assert(__builtin_offsetof(R6ScenePoseRecord, field_b0) == 0xb0, "pose b0");
_Static_assert(__builtin_offsetof(R6ScenePoseRecord, field_d0) == 0xd0, "pose d0");
_Static_assert(__builtin_offsetof(R6ScenePoseRecord, field_e2) == 0xe2, "pose e2");
#endif

extern const u32 r6_scene_header0_0053c56c[];
extern const u32 r6_scene_header1_0053c4e4[];
void r6_scene_dispatch_add_handler(R6SceneBigDispatchObj *self, void (*fn)(u32 arg), u32 arg);
void r6_scene_chain54_clear(R6SceneChain54Source *source, R6SceneChain54Table *table);
void r6_scene_copy_nine_words(R6SceneWords9 *dst, const R6SceneWords9 *src);
const u8 * r6_scene_pair_offset(const u8 *base, u32 arg);
void r6_scene_call_handlers(R6SceneHandlerSource *source, R6SceneCallTargets *targets, u32 argument);
void r6_scene_chain8_clear_bit(R6SceneChainRootE2 *source, R6SceneChainTable44 *table);
R6SceneNode8 * r6_scene_node_lookup(R6SceneLookupObj *self, u32 row, s16 key);
void r6_scene_copy_blocks(R6SceneCopyObj *self, const R6SceneCopyBlock *src);
u32 r6_scene_copy_header(const u32 *format_source, u32 *out);
void r6_scene_mask_merge_combine(R6SceneMaskBlock *dst, const R6SceneMaskBlock *src);
void r6_scene_pose_update(R6ScenePoseRecord *self, R6ScenePoseCaller *caller);

typedef struct R6SceneScaleSix {
    GT_PTR32(R6SceneScaleTarget) object;
    u32 field_04;
    u32 field_08;
    u32 field_0c;
    u32 field_10;
    u32 field_14;
    u32 field_18;
} R6SceneScaleSix;

struct R6SceneMemberFnU32;
typedef u32 (*GtFn_R6SceneMemberFnU32_fn)(struct R6SceneMemberFnU32 *);
typedef struct R6SceneMemberFnU32 {
    u8 pad_000[0x34];
    GT_FNPTR32(GtFn_R6SceneMemberFnU32_fn) fn;
} R6SceneMemberFnU32;

struct R6SceneStreamObj;
typedef u8 (*GtFn_R6SceneStreamObj_fn)(struct R6SceneStreamObj *);
typedef struct R6SceneStreamObj {
    u8 pad_000[0x34];
    GT_FNPTR32(GtFn_R6SceneStreamObj_fn) fn;
    u8 pad_038[6];
    s16 field_3e;
    u8 pad_040[0x10];
    float field_50;
    u8 pad_054;
    u8 field_55;
} R6SceneStreamObj;

#if __SIZEOF_POINTER__ == 4
_Static_assert(__builtin_offsetof(R6SceneScaleSix, field_18) == 0x18, "scale six 18");
_Static_assert(__builtin_offsetof(R6SceneMemberFnU32, fn) == 0x34, "member fn u32");
_Static_assert(__builtin_offsetof(R6SceneStreamObj, fn) == 0x34, "stream fn");
_Static_assert(__builtin_offsetof(R6SceneStreamObj, field_3e) == 0x3e, "stream 3e");
_Static_assert(__builtin_offsetof(R6SceneStreamObj, field_50) == 0x50, "stream 50");
_Static_assert(__builtin_offsetof(R6SceneStreamObj, field_55) == 0x55, "stream 55");
#endif
s32 r6_scene_chain_filter_12(GT_PTR32(R6SceneFilterNode) *out, u32 key, u32 wanted);
s32 r6_scene_chain_filter_20(GT_PTR32(R6SceneFilterNode) *out, u32 key, u32 wanted);
void r6_scene_scale_six(R6SceneScaleSix *self, float fvalue2, float fvalue3, float fvalue4, float fvalue5);
void r6_scene_scale_six_b(R6SceneScaleSix *self);
s32 r6_scene_digit_accum(R6SceneMemberFnU32 *self, s32 count);
void r6_scene_stream_parse(R6SceneStreamObj *self);

typedef struct R6SceneSelf5c {
    u8 pad_000[0x5c];
    u8 field_5c;
} R6SceneSelf5c;

typedef struct R6SceneObjC8 {
    u8 pad_000[0xc8];
    u8 field_c8;
} R6SceneObjC8;

typedef struct R6SceneBoxC8 {
    GT_PTR32(R6SceneObjC8) ptr;
} R6SceneBoxC8;

typedef struct R6SceneObj10 {
    u8 pad_000[0x10];
    u8 field_10;
} R6SceneObj10;

typedef struct R6SceneBox10 {
    GT_PTR32(R6SceneObj10) ptr;
} R6SceneBox10;

typedef struct R6SceneTailObj38 {
    u8 pad_000[0x38];
    GT_PTR32(void) ptr;
} R6SceneTailObj38;

typedef struct R6SceneMaskState {
    u8 pad_000[0x2a0];
    u32 field_2a0;
} R6SceneMaskState;

typedef struct R6SceneStateHolder {
    u8 pad_000[4];
    GT_PTR32(R6SceneMaskState) state;
} R6SceneStateHolder;

#if __SIZEOF_POINTER__ == 4
_Static_assert(__builtin_offsetof(R6SceneSelf5c, field_5c) == 0x5c, "self 5c");
_Static_assert(__builtin_offsetof(R6SceneObjC8, field_c8) == 0xc8, "obj c8");
_Static_assert(__builtin_offsetof(R6SceneObj10, field_10) == 0x10, "obj 10");
_Static_assert(__builtin_offsetof(R6SceneTailObj38, ptr) == 0x38, "tail obj 38");
_Static_assert(__builtin_offsetof(R6SceneMaskState, field_2a0) == 0x2a0, "mask state 2a0");
_Static_assert(__builtin_offsetof(R6SceneStateHolder, state) == 4, "state holder");
#endif

extern u8 r6_scene_data_00565170[];
extern u8 r6_scene_data_0053c4ac[];
extern u8 r6_scene_data_005433e8[];
extern u32 r6_scene_data_0054334c[];
extern const u8 r6_scene_vtable_004d2da8[];
extern void r6_scene_fn_0032e52c(void *p);
extern u32 r6_scene_fn_004160c4(void *p);
extern void r6_scene_fn_002fa3f8(void *self, void *vec, void *self2);
extern u32 r6_scene_fn_002fc66c(void *a, void *b, void *c, void *d, void *e);
extern void r6_scene_fn_00301dc4(void *p, s32, s32);
extern void r6_scene_fn_003304e0(void *p);
extern u32 r6_scene_fn_0033057c(void *p);
extern u32 r6_scene_fn_003069f4(u32 *p);
extern int r6_scene_fn_003088d8(void *a, void *b, void *c, u32 d, u32 e);
extern void r6_scene_fn_0030cc74(void *p, void *self);
extern int r6_scene_fn_0030b824(u32 a, u32 b, u32 c);
extern void r6_scene_fn_00346ce0(u32 a, u32 b, void *);
extern void r6_scene_fn_0043dafc(u32 a, u32 b);
extern u32 r6_scene_fn_002d0430(void *self);
extern void r6_scene_fn_002edc40(R6SceneMaskState *state, u32 a, u32 mask);
extern u32 r6_scene_fn_00305658(void *p);
void r6_scene_tail_0032e52c(void);
u32 r6_scene_tail_004160c4(void);
void r6_scene_tail_002fa3f8(R6SceneSelf5c *self);
u32 r6_scene_tail_002fc66c(void *a, void *b, void *c);
void r6_scene_tail_00301dc4(R6SceneBoxC8 *box, u32 value2, u32 value3);
u32 r6_scene_tail_00305658(R6SceneBox10 *box);
void r6_scene_tail_003304e0(void);
u32 r6_scene_tail_0033057c(void);
u32 r6_scene_tail_003069f4(void);
u32 r6_scene_tail_003088d8(void *a, void *b, void *c);
void r6_scene_tail_0030cc74(R6SceneTailObj38 *self);
u32 r6_scene_tail_0030b824(u32 a);
void r6_scene_tail_00346ce0(u32 a, u32 b, void *object3);
u32 r6_scene_store_vtable_004d2da8(R6SceneVtblObj *self);
void r6_scene_tail_002edc40(R6SceneStateHolder *self, u32 a, u32 mask);
void r6_scene_tail_0043dafc(u32 a, u32 b);
void r6_scene_tail_0043dafc_b(u32 a, u32 b);

typedef struct R6SceneTailObj04 {
    u8 pad_000[4];
    u8 field_04;
} R6SceneTailObj04;

typedef struct R6SceneTailObj08 {
    u8 pad_000[4];
    u16 field_04;
    u8 pad_006[2];
    u8 field_08;
} R6SceneTailObj08;

typedef struct R6SceneTailObj2c {
    u8 pad_000[0x2c];
    u8 field_2c;
} R6SceneTailObj2c;

typedef struct R6SceneTailObj40 {
    u8 pad_000[0x40];
    u8 field_40;
} R6SceneTailObj40;

typedef struct R6SceneTwoWords {
    u8 pad_000[4];
    u32 field_04;
    u32 field_08;
} R6SceneTwoWords;

typedef struct R6SceneVtblObjPlus {
    GT_PTR32(const void) vtbl;
    u8 field_04;
} R6SceneVtblObjPlus;

#if __SIZEOF_POINTER__ == 4
_Static_assert(__builtin_offsetof(R6SceneTailObj04, field_04) == 4, "tail 04");
_Static_assert(__builtin_offsetof(R6SceneTailObj08, field_04) == 4, "tail 08 04");
_Static_assert(__builtin_offsetof(R6SceneTailObj08, field_08) == 8, "tail 08 08");
_Static_assert(__builtin_offsetof(R6SceneTailObj2c, field_2c) == 0x2c, "tail 2c");
_Static_assert(__builtin_offsetof(R6SceneTailObj40, field_40) == 0x40, "tail 40");
_Static_assert(__builtin_offsetof(R6SceneTwoWords, field_08) == 8, "two words 08");
_Static_assert(__builtin_offsetof(R6SceneVtblObjPlus, field_04) == 4, "vtbl obj plus 04");
#endif

extern const u8 r6_scene_vtable_004d3c38[];
extern void r6_scene_fn_0043c63c(void *a, void *b);
extern void r6_scene_fn_0043c6a4(void *a, void *b, u32 c);
extern void r6_scene_fn_0043c7b4(void *a, void *b);
extern void r6_scene_fn_0043c89c(void *a, void *b);
extern void r6_scene_fn_0043da04(void *a, void *b);
extern void r6_scene_fn_p_0043dafc(void *a, void *b);
extern u32 r6_scene_fn_0043b598(void *p, u32 a, u32 b);
extern void r6_scene_fn_00324be0(void);
extern void r6_scene_fn_00304b60(void *obj, void *src);
extern void r6_scene_fn_003048f0(void *obj, void *src);
void r6_scene_tail_0043c63c(R6SceneTailObj04 *self, void *arg);
void r6_scene_tail_0043c6a4(R6SceneTailObj08 *self, void *arg);
void r6_scene_tail_0043c7b4(R6SceneTailObj04 *self, void *arg);
void r6_scene_tail_0043c89c(R6SceneObj10 *self, void *arg);
void r6_scene_tail_0043da04(R6SceneTailObj2c *self, void *arg);
void r6_scene_tail_0043dafc_c(void *a, void *b);
void r6_scene_tail_0043dafc_d(R6SceneTailObj40 *self, void *arg);
void r6_scene_tail_0043b598(R6SceneTwoWords *self);
void r6_scene_tail_copy_blocks(GT_PTR32(R6SceneCopyObj) *box, R6SceneCopyBlock *src);
void r6_scene_tail_00304b60(GT_PTR32(void) *box, void *src);
void r6_scene_init_vtbl_7c38(R6SceneVtblObjPlus *self);
void r6_scene_init_vtbl_7c38_b(R6SceneVtblObjPlus *self);

typedef struct R6SceneSemaBox {
    u32 sema;
} R6SceneSemaBox;

#if __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(R6SceneSemaBox) == 4, "sema box");
#endif

extern const char r6_scene_str_0048cf1c[];
extern const char r6_scene_str_0048cf28[];
extern void r6_scene_fn_002d55ec(float);
extern s32 r6_scene_fn_002d6094(u32 a, u32 b, u32 c, u32 d);
extern int r6_scene_fn_002d88dc(u32 a, u32 b, u32 c, const char *d);
extern void r6_scene_fn_f_002db880(float x, u32, u32);
extern void r6_scene_fn_002db880(u32 a, u32 b, float);
extern void r6_scene_fn_f_002db94c(float x, u32, u32);
extern void r6_scene_fn_i_002db94c(u32 a, u32 b, float);
extern void r6_scene_fn_f_002dbacc(float x, u32, u32);
extern void r6_scene_fn_i_002dbacc(u32 a, u32 b, float);
extern void r6_scene_fn_f_002dbb98(float x, u32);
extern void r6_scene_fn_i_002dbb98(u32 a, float);
extern int r6_scene_fn_00476a08(u32 a, u32 b);
extern s32 r6_scene_fn_00331fd8(u32 a, u32 b);
void r6_scene_call_002d55ec_zero(float fvalue1);
void r6_scene_call_002d55ec_one(float fvalue1);
s32 r6_scene_call_002d6094(u32 a, u32 b);
u32 r6_scene_playname_lookup(u32 a, u32 b);
void r6_scene_confname_lookup(u32 a, u32 b);
void r6_scene_call_002db880_fzero(u32 value1, u32 value2);
void r6_scene_call_002db880_arg0(u32 a, float fvalue2);
void r6_scene_call_002db94c_fzero(u32 value1, u32 value2);
void r6_scene_call_002db94c_arg0(u32 a, float fvalue2);
void r6_scene_call_002dbacc_fzero(u32 value1, u32 value2);
void r6_scene_call_002dbacc_arg0(u32 a, float fvalue2);
void r6_scene_call_002dbb98_fzero(u32 value1);
void r6_scene_call_002dbb98_zero(float fvalue1);
void r6_scene_signal_sema_box(R6SceneSemaBox *box);
s32 r6_scene_tail_00331fd8(const u32 *a, const u32 *b);

#ifdef __mips__
static inline float r6_scene_sqrtf(float x)
{
    float y;
    __asm__("sqrt.s %0, %1" : "=f"(y) : "f"(x));
    return y;
}

static inline float r6_scene_fabsf(float x)
{
    float y;
    __asm__("abs.s %0, %1" : "=f"(y) : "f"(x));
    return y;
}
#else
static inline float r6_scene_sqrtf(float x)
{
    return __builtin_sqrtf(x);
}

static inline float r6_scene_fabsf(float x)
{
    return __builtin_fabsf(x);
}
#endif

#endif
