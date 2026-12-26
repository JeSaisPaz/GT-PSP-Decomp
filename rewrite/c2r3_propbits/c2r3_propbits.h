/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
/* GT PSP EBOOT 0x00195070..0x001d029c - read a byte property into bits of a flag word.
 * Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#ifndef C2R3_PROPBITS_H
#define C2R3_PROPBITS_H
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

struct R3PropertyVisitor {
    GT_PTR32(const R3PropertyVisitorVtable) vtable;
};
typedef void (*GtFn_R3PropertyVisitorVtable_read)(R3PropertyVisitor *, R3PropDescriptor *, const R3PropertyVisitorVtable *, float);
typedef struct R3PropertyVisitorVtable {
    u8 pad_000[8];
    GT_FNPTR32(GtFn_R3PropertyVisitorVtable_read) read;
} R3PropertyVisitorVtable;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R3PropDescriptor, text) == 0x04, "R3PropDescriptor text");
_Static_assert(offsetof(R3PropDescriptor, tag) == 0x08, "R3PropDescriptor tag");
_Static_assert(offsetof(R3PropDescriptor, field) == 0x0c, "R3PropDescriptor field");
_Static_assert(offsetof(R3PropertyVisitorVtable, read) == 0x08, "R3PropertyVisitorVtable read");
_Static_assert(sizeof(R3PropertyVisitor) == 4, "R3PropertyVisitor size");
_Static_assert(sizeof(R3PropertyVisitorVtable) == 12, "R3PropertyVisitorVtable size");
_Static_assert(sizeof(R3PropDescriptor) == 16, "R3PropDescriptor size");
#endif

typedef struct R3FlagOwner {
    u8 pad_000[96];
    u32 flags_060;
    u8 pad_064[200];
    u32 flags_12c;
    u8 pad_130[8];
    u32 flags_138;
    u8 pad_13c[16];
    u32 flags_14c;
} R3FlagOwner;
_Static_assert(offsetof(R3FlagOwner, flags_060) == 0x60, "flags_060");
_Static_assert(offsetof(R3FlagOwner, flags_12c) == 0x12c, "flags_12c");
_Static_assert(offsetof(R3FlagOwner, flags_138) == 0x138, "flags_138");
_Static_assert(offsetof(R3FlagOwner, flags_14c) == 0x14c, "flags_14c");

extern u8 r3_empty_string_00570fdc[];
extern u8 r3_empty_string_rep_00570fd0[];
extern s32 r3_string_decrement_0035c804(u8 *text, s32 decrement);
extern void r3_string_dispose_0038142c(u8 *rep, u8 *scratch);
extern const R3PropertyVtable r3_property_vtable_004c99c0;
extern const R3PropertyVtable r3_property_vtable_004c99f0;
extern const R3PropertyVtable r3_property_vtable_004c9978;
extern const R3PropertyVtable r3_property_base_004c9990;
void r3pb_001a20a4_read_property_bits(R3FlagOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3pb_001a221c_read_property_bits(R3FlagOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3pb_001a2394_read_property_bits(R3FlagOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3pb_001a2450_read_property_bits(R3FlagOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3pb_001a250c_read_property_bits(R3FlagOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3pb_001a25c8_read_property_bits(R3FlagOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3pb_001a2684_read_property_bits(R3FlagOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3pb_001ba1b0_read_property_bits(R3FlagOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3pb_001d0068_read_property_bits(R3FlagOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3pb_001d0124_read_property_bits(R3FlagOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3pb_001d029c_read_property_bits(R3FlagOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3pb_00195370_read_property_bits(R3FlagOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3pb_001a2160_read_property_bits(R3FlagOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3pb_001a22d8_read_property_bits(R3FlagOwner *self, R3PropertyVisitor *visitor, float fvalue3);
#endif
