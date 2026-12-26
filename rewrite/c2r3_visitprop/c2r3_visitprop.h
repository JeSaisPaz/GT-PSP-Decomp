/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
/* GT PSP EBOOT 0x0018917c..0x001d0c00 - property visitor wrappers handing a member to the visitor's virtual slot +8. */
#ifndef C2R3_VISITPROP_H
#define C2R3_VISITPROP_H
#include "../include/gt_types.h"

typedef struct R3PropertyVtable R3PropertyVtable;
typedef struct R3PropertyVisitorVtable R3PropertyVisitorVtable;
typedef struct R3PropertyVisitor R3PropertyVisitor;

typedef struct R3PropDescriptor {
    GT_PTR32(const R3PropertyVtable) vtable;
    GT_PTR32(u8) text;
    s32 tag;
    GT_PTR32(void) field;
} R3PropDescriptor;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R3PropDescriptor, text) == 0x04, "R3PropDescriptor text");
_Static_assert(offsetof(R3PropDescriptor, tag) == 0x08, "R3PropDescriptor tag");
_Static_assert(offsetof(R3PropDescriptor, field) == 0x0c, "R3PropDescriptor field");
#endif

struct R3PropertyVisitor {
    GT_PTR32(const R3PropertyVisitorVtable) vtable;
};
typedef void (*GtFn_R3PropertyVisitorVtable_visit)(R3PropertyVisitor *, R3PropDescriptor *, void *, const R3PropertyVisitorVtable *, float);
typedef struct R3PropertyVisitorVtable {
    u8 pad_000[8];
    GT_FNPTR32(GtFn_R3PropertyVisitorVtable_visit) visit;
} R3PropertyVisitorVtable;
_Static_assert(offsetof(R3PropertyVisitorVtable, visit) == 0x08, "R3PropertyVisitorVtable visit");
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(R3PropertyVisitor) == 4, "R3PropertyVisitor size");
_Static_assert(sizeof(R3PropertyVisitorVtable) == 12, "R3PropertyVisitorVtable size");
_Static_assert(sizeof(R3PropDescriptor) == 16, "R3PropDescriptor size");
#endif

typedef struct R3PropOwner {
    u8 pad_000[32];
    u8 field_020;
    u8 pad_021[3];
    u8 field_024;
    u8 pad_025[63];
    u8 field_064;
    u8 pad_065[27];
    u8 field_080;
    u8 pad_081[15];
    u8 field_090;
    u8 pad_091[15];
    u8 field_0a0;
    u8 pad_0a1[7];
    u8 field_0a8;
    u8 pad_0a9[27];
    u8 field_0c4;
    u8 pad_0c5[3];
    u8 field_0c8;
    u8 field_0c9;
    u8 field_0ca;
    u8 field_0cb;
    u8 pad_0cc[84];
    u8 field_120;
    u8 pad_121[3];
    u8 field_124;
    u8 pad_125[3];
    u8 field_128;
    u8 pad_129[3];
    u8 field_12c;
    u8 pad_12d[3];
    u8 field_130;
    u8 pad_131[3];
    u8 field_134;
    u8 pad_135[3];
    u8 field_138;
    u8 pad_139[3];
    u8 field_13c;
    u8 pad_13d[3];
    u8 field_140;
    u8 pad_141[3];
    u8 field_144;
    u8 pad_145[3];
    u8 field_148;
    u8 pad_149[160];
    u8 field_1e9;
} R3PropOwner;
_Static_assert(offsetof(R3PropOwner, field_020) == 0x20, "field_020");
_Static_assert(offsetof(R3PropOwner, field_024) == 0x24, "field_024");
_Static_assert(offsetof(R3PropOwner, field_064) == 0x64, "field_064");
_Static_assert(offsetof(R3PropOwner, field_080) == 0x80, "field_080");
_Static_assert(offsetof(R3PropOwner, field_090) == 0x90, "field_090");
_Static_assert(offsetof(R3PropOwner, field_0a0) == 0xa0, "field_0a0");
_Static_assert(offsetof(R3PropOwner, field_0a8) == 0xa8, "field_0a8");
_Static_assert(offsetof(R3PropOwner, field_0c4) == 0xc4, "field_0c4");
_Static_assert(offsetof(R3PropOwner, field_0c8) == 0xc8, "field_0c8");
_Static_assert(offsetof(R3PropOwner, field_0c9) == 0xc9, "field_0c9");
_Static_assert(offsetof(R3PropOwner, field_0ca) == 0xca, "field_0ca");
_Static_assert(offsetof(R3PropOwner, field_0cb) == 0xcb, "field_0cb");
_Static_assert(offsetof(R3PropOwner, field_120) == 0x120, "field_120");
_Static_assert(offsetof(R3PropOwner, field_124) == 0x124, "field_124");
_Static_assert(offsetof(R3PropOwner, field_128) == 0x128, "field_128");
_Static_assert(offsetof(R3PropOwner, field_12c) == 0x12c, "field_12c");
_Static_assert(offsetof(R3PropOwner, field_130) == 0x130, "field_130");
_Static_assert(offsetof(R3PropOwner, field_134) == 0x134, "field_134");
_Static_assert(offsetof(R3PropOwner, field_138) == 0x138, "field_138");
_Static_assert(offsetof(R3PropOwner, field_13c) == 0x13c, "field_13c");
_Static_assert(offsetof(R3PropOwner, field_140) == 0x140, "field_140");
_Static_assert(offsetof(R3PropOwner, field_144) == 0x144, "field_144");
_Static_assert(offsetof(R3PropOwner, field_148) == 0x148, "field_148");
_Static_assert(offsetof(R3PropOwner, field_1e9) == 0x1e9, "field_1e9");

extern u8 r3_empty_string_00570fdc[];
extern u8 r3_empty_string_rep_00570fd0[];
extern s32 r3_string_decrement_0035c804(u8 *text, s32 decrement);
extern void r3_string_dispose_0038142c(u8 *rep, u8 *scratch);
extern const R3PropertyVtable r3_property_vtable_004c9978;
extern const R3PropertyVtable r3_property_vtable_004c99a8;
extern const R3PropertyVtable r3_property_vtable_004c99c0;
extern const R3PropertyVtable r3_property_vtable_004c99d8;
extern const R3PropertyVtable r3_property_vtable_004c99f0;
extern const R3PropertyVtable r3_property_vtable_004c9a38;
extern const R3PropertyVtable r3_property_vtable_004ca498;
extern const R3PropertyVtable r3_property_vtable_004ca700;
extern const R3PropertyVtable r3_property_base_004c9990;

void r3vp_0018917c_visit_property(R3PropOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3vp_00190348_visit_property(R3PropOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3vp_001903e8_visit_property(R3PropOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3vp_00191a78_visit_property(R3PropOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3vp_00191b18_visit_property(R3PropOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3vp_001952d0_visit_property(R3PropOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3vp_001955d4_visit_property(R3PropOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3vp_0019753c_visit_property(R3PropOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3vp_0019c158_visit_property(R3PropOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3vp_0019c360_visit_property(R3PropOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3vp_0019c400_visit_property(R3PropOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3vp_0019e194_visit_property(R3PropOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3vp_0019e3a4_visit_property(R3PropOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3vp_0019e444_visit_property(R3PropOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3vp_001a1ef4_visit_property(R3PropOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3vp_001a2740_visit_property(R3PropOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3vp_001a27e0_visit_property(R3PropOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3vp_001a2880_visit_property(R3PropOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3vp_001b5d20_visit_property(R3PropOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3vp_001b5dc0_visit_property(R3PropOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3vp_001bf0f0_visit_property(R3PropOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3vp_001bf190_visit_property(R3PropOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3vp_001bf230_visit_property(R3PropOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3vp_001bf2d0_visit_property(R3PropOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3vp_001bf370_visit_property(R3PropOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3vp_001bf410_visit_property(R3PropOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3vp_001bf4b0_visit_property(R3PropOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3vp_001bf550_visit_property(R3PropOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3vp_001c7c28_visit_property(R3PropOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3vp_001c7cc8_visit_property(R3PropOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3vp_001c7d68_visit_property(R3PropOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3vp_001c7e08_visit_property(R3PropOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3vp_001c7ea8_visit_property(R3PropOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3vp_001cfd5c_visit_property(R3PropOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3vp_001d0358_visit_property(R3PropOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3vp_001d05a8_visit_property(R3PropOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3vp_001d0648_visit_property(R3PropOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3vp_001d06e8_visit_property(R3PropOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3vp_001d0788_visit_property(R3PropOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3vp_001d0828_visit_property(R3PropOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3vp_001d08c8_visit_property(R3PropOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3vp_001d0a20_visit_property(R3PropOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3vp_001d0ac0_visit_property(R3PropOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3vp_001d0b60_visit_property(R3PropOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3vp_001d0c00_visit_property(R3PropOwner *self, R3PropertyVisitor *visitor, float fvalue3);
#endif
