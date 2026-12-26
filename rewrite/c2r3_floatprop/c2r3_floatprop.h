/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
/* GT PSP EBOOT 0x00188258..0x001914a0 - simple float property wrappers for MTextFace, MTextBoxFace and MScrollRange. */
#ifndef C2R3_FLOATPROP_H
#define C2R3_FLOATPROP_H
#include "../include/gt_types.h"

typedef struct R3FPOwner R3FPOwner;
typedef struct R3FPFace R3FPFace;
typedef struct R3FPScriptObject R3FPScriptObject;
typedef struct R3FPScriptVtable R3FPScriptVtable;
typedef struct R3FPSlot R3FPSlot;

struct R3FPScriptObject { GT_PTR32(const R3FPScriptVtable) vtable_000; };
typedef float (*GtFn_R3FPScriptVtable_float_value)(R3FPScriptObject *);
struct R3FPScriptVtable {
    u8 pad_000[0x54];
    GT_FNPTR32(GtFn_R3FPScriptVtable_float_value) float_value;
};
typedef struct R3FPSlot { GT_PTR32(R3FPScriptObject) value_00; } R3FPSlot;

struct R3FPFace {
    u8 pad_000[0x128];
    float f_128;
    u8 pad_12c[0xc];
    float f_138;
    u8 pad_13c[0x24];
    float f_160;
    u8 pad_164[0x14];
    float f_178;
    u8 pad_17c[0x24];
    float f_1a0;
    u8 pad_1a4[8];
    float f_1ac;
    float f_1b0;
    u8 pad_1b4[0x38];
    float f_1ec;
    float f_1f0;
};

extern void r3fp_fill_textface_001856cc(GT_PTR32(R3FPFace) *out, R3FPOwner *owner);
extern void r3fp_fill_textboxface_0018a170(GT_PTR32(R3FPFace) *out, R3FPOwner *owner);
extern void r3fp_fill_scrollrange_00191460(GT_PTR32(R3FPFace) *out, R3FPOwner *owner);
extern void r3fp_assert_00257b7c(const char *message);
extern void r3fp_assign_smart_00257ad8(R3FPSlot *out, R3FPScriptObject *value);
extern u32 r3fp_release_002579ec(void *slot);
extern void r3fp_make_float_00283eec(R3FPSlot *out, float value);

extern const char r3fp_msg_mtextface_0049f9f0[];
extern const char r3fp_msg_mtextboxface_0049fcb8[];
extern const char r3fp_msg_mscrollrange_004a0294[];
extern const char r3fp_msg_hobject_textface_0049f9e8[];
extern const char r3fp_msg_hobject_textboxface_0049fc7c[];
extern const char r3fp_msg_hobject_scrollrange_004a0208[];

static __inline__ __attribute__((unused)) float r3fp_float_bits(u32 bits)
{
    union {
        u32 bits;
        float value;
    } view;
    view.bits = bits;
    return view.value;
}

#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R3FPFace, f_128) == 0x128, "R3FPFace f_128");
_Static_assert(offsetof(R3FPFace, f_138) == 0x138, "R3FPFace f_138");
_Static_assert(offsetof(R3FPFace, f_160) == 0x160, "R3FPFace f_160");
_Static_assert(offsetof(R3FPFace, f_178) == 0x178, "R3FPFace f_178");
_Static_assert(offsetof(R3FPFace, f_1a0) == 0x1a0, "R3FPFace f_1a0");
_Static_assert(offsetof(R3FPFace, f_1ac) == 0x1ac, "R3FPFace f_1ac");
_Static_assert(offsetof(R3FPFace, f_1b0) == 0x1b0, "R3FPFace f_1b0");
_Static_assert(offsetof(R3FPFace, f_1ec) == 0x1ec, "R3FPFace f_1ec");
_Static_assert(offsetof(R3FPFace, f_1f0) == 0x1f0, "R3FPFace f_1f0");
#endif

u32 r3fp_00188258_mtextface_1ac(R3FPSlot *result, R3FPOwner *owner, s32 mode, R3FPSlot *holder);
u32 r3fp_0018834c_mtextface_1b0(R3FPSlot *result, R3FPOwner *owner, s32 mode, R3FPSlot *holder);
u32 r3fp_00188630_mtextface_138(R3FPSlot *result, R3FPOwner *owner, s32 mode, R3FPSlot *holder);
u32 r3fp_00188948_mtextface_160(R3FPSlot *result, R3FPOwner *owner, s32 mode, R3FPSlot *holder);
u32 r3fp_0018b26c_mtextboxface_1ec(R3FPSlot *result, R3FPOwner *owner, s32 mode, R3FPSlot *holder);
u32 r3fp_0018b360_mtextboxface_1f0(R3FPSlot *result, R3FPOwner *owner, s32 mode, R3FPSlot *holder);
u32 r3fp_0018b644_mtextboxface_178(R3FPSlot *result, R3FPOwner *owner, s32 mode, R3FPSlot *holder);
u32 r3fp_0018b95c_mtextboxface_1a0(R3FPSlot *result, R3FPOwner *owner, s32 mode, R3FPSlot *holder);
u32 r3fp_001914a0_mscrollrange_128(R3FPSlot *result, R3FPOwner *owner, s32 mode, R3FPSlot *holder);
#endif
