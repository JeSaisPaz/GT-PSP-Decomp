/* GT PSP EBOOT 0x001853a4..0x001a54b8 - small wrappers: callbacks through delegate slots and compact field helpers.
 */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#ifndef C2R3_SMALL2_H
#define C2R3_SMALL2_H
#include "../include/gt_types.h"

typedef struct R3SmallEventObject R3SmallEventObject;
typedef struct R3SmallText R3SmallText;
typedef struct R3SmallTextOwner {
    u8 pad_000[0x1e0];
    GT_PTR32(R3SmallText) text_1e0;
} R3SmallTextOwner;
typedef struct R3Delegate R3Delegate;
typedef void (*GtFn_R3DelegateVtable_call_08)(R3Delegate *, void *, u32);
typedef void (*GtFn_R3DelegateVtable_call_0c)(R3Delegate *, void *, u32);
typedef void (*GtFn_R3DelegateVtable_call_24)(R3Delegate *, void *, u32);
typedef struct R3DelegateVtable {
    u8 pad_000[8];
    GT_FNPTR32(GtFn_R3DelegateVtable_call_08) call_08;
    GT_FNPTR32(GtFn_R3DelegateVtable_call_0c) call_0c;
    u8 pad_010[0x14];
    GT_FNPTR32(GtFn_R3DelegateVtable_call_24) call_24;
} R3DelegateVtable;
struct R3Delegate { GT_PTR32(const R3DelegateVtable) vtable; };
typedef struct R3DelegateOwnerA {
    u8 pad_000[0x11c];
    GT_PTR32(R3Delegate) delegate_11c;
} R3DelegateOwnerA;
typedef struct R3DelegateOwnerB {
    u8 pad_000[0x64];
    GT_PTR32(R3Delegate) delegate_64;
} R3DelegateOwnerB;
typedef struct R3TimerObject {
    u8 pad_000[0x4bc];
    s32 remaining_4bc;
    u8 active_4c0;
} R3TimerObject;
typedef struct R3SetMap {
    u8 header_00[4];
    u8 sentry_04;
    u8 rest_05[0x7b];
} R3SetMap;
typedef struct R3MapKeySlot { GT_PTR32(u8) text_00; } R3MapKeySlot;
typedef struct R3SetOwner {
    u8 pad_000[0x16c];
    R3SetMap map_16c;
} R3SetOwner;
typedef struct R3QuadWord { u32 word_00, word_04, word_08, word_0c; } R3QuadWord;
typedef struct R3QuadOwner {
    u8 pad_000[0xa0];
    R3QuadWord quad_a0;
} R3QuadOwner;
typedef struct R3SimpleVtableObj {
    GT_PTR32(const u8) vtable_00;
    u8 pad_004[0x10];
    u32 word_14;
    u8 byte_18;
} R3SimpleVtableObj;
typedef struct R3SoundOwner {
    u8 pad_000[0x13c];
    u32 flags_13c;
} R3SoundOwner;
_Static_assert(offsetof(R3TimerObject, remaining_4bc) == 0x4bc, "remaining_4bc");
_Static_assert(offsetof(R3TimerObject, active_4c0) == 0x4c0, "active_4c0");
_Static_assert(offsetof(R3SetMap, sentry_04) == 4, "sentry_04");
_Static_assert(offsetof(R3SetOwner, map_16c) == 0x16c, "map_16c");
_Static_assert(offsetof(R3QuadWord, word_0c) == 0x0c, "word_0c");
_Static_assert(offsetof(R3QuadOwner, quad_a0) == 0xa0, "quad_a0");
_Static_assert(offsetof(R3SoundOwner, flags_13c) == 0x13c, "flags_13c");
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R3DelegateVtable, call_08) == 0x08, "call_08");
_Static_assert(offsetof(R3DelegateVtable, call_0c) == 0x0c, "call_0c");
_Static_assert(offsetof(R3DelegateVtable, call_24) == 0x24, "call_24");
_Static_assert(offsetof(R3SimpleVtableObj, word_14) == 0x14, "word_14");
_Static_assert(offsetof(R3SimpleVtableObj, byte_18) == 0x18, "byte_18");
_Static_assert(offsetof(R3SmallTextOwner, text_1e0) == 0x1e0, "text_1e0");
_Static_assert(offsetof(R3DelegateOwnerA, delegate_11c) == 0x11c, "delegate_11c");
_Static_assert(offsetof(R3DelegateOwnerB, delegate_64) == 0x64, "delegate_64");
_Static_assert(sizeof(R3Delegate) == 4, "R3Delegate size");
_Static_assert(sizeof(R3MapKeySlot) == 4, "R3MapKeySlot size");
_Static_assert(sizeof(R3SimpleVtableObj) == 0x1c, "R3SimpleVtableObj size");
#endif

extern const u8 r3_small2_vtable_004c8620[];
extern const char r3_small2_text_0049f9b4[];
extern void r3_small2_assert_00257b7c(const char *message);
extern void r3_small2_setup_001fc9bc(R3SmallEventObject *obj);
extern void r3_small2_setup_001fe218(R3SmallEventObject *obj, void *);
extern void r3_small2_dec_arrow_00195cb4(R3SmallEventObject *obj, u32 flag);
extern u32 r3_small2_decrease_00189854(R3TimerObject *obj, s32 delta);
extern u32 r3_small2_increase_001898a0(R3TimerObject *obj, s32 delta);
extern u8 *r3_small2_find_003f23a8(R3SetMap *map, R3MapKeySlot *key);
extern u32 r3_small2_text_001c8068(R3SmallText *text);
extern u8 *r3_small2_text_001c7f68(R3SmallText *text);
extern u8 *r3_small2_text_001c7f70(R3SmallText *text);
extern void r3_small2_base_00272acc(R3SimpleVtableObj *obj);
extern void r3_small2_sound_0019bd68(R3SoundOwner *obj, u32 argument);

void r3s2_00195f68_setup_arrow(R3SmallEventObject *obj);
void r3s2_00195f94_setup_arrow(R3SmallEventObject *obj, void *object2);
void r3s2_001a4c40_forward_delegate(R3DelegateOwnerA *owner, u32 argument);
void r3s2_001a4d0c_forward_delegate(R3DelegateOwnerB *owner, u32 argument);
void r3s2_001a4d3c_forward_delegate(R3DelegateOwnerB *owner, u32 argument);
u32 r3s2_001898a0_increase(R3TimerObject *obj, s32 delta);
u32 r3s2_001898d4_adjust(R3TimerObject *obj, s32 delta);
u32 r3s2_001a0250_map_not_sentry(R3SetOwner *owner, R3MapKeySlot *key);
void r3s2_001a54b8_copy_quad(R3QuadOwner *owner, const R3QuadWord *source);
u32 r3s2_001853a4_text_call(R3SmallTextOwner *owner);
u8 *r3s2_001853dc_text_plus0c(R3SmallTextOwner *owner);
u8 *r3s2_00185414_text_plus10(R3SmallTextOwner *owner);
void r3s2_0018d634_ctor(R3SimpleVtableObj *obj);
void r3s2_0018d66c_ctor(R3SimpleVtableObj *obj);
u32 r3s2_0019c120_enter_sound(R3SoundOwner *obj, u32 argument);
#endif
