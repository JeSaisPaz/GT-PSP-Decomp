/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
/* GT PSP EBOOT 0x00188f64..0x0018921c - read a string property into the MLocalizedText member +0x1e0.
 * Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#ifndef C2R3_READSTR_H
#define C2R3_READSTR_H
#include "../include/gt_types.h"

typedef struct R3PropertyVtable R3PropertyVtable;
typedef struct R3PropertyVisitorVtable R3PropertyVisitorVtable;
typedef struct R3PropertyVisitor R3PropertyVisitor;
typedef struct R3LocalizedText R3LocalizedText;
typedef struct R3LocalizedStringOwner {
    u8 pad_000[0x1e0];
    GT_PTR32(R3LocalizedText) text_1e0;
} R3LocalizedStringOwner;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R3LocalizedStringOwner, text_1e0) == 0x1e0, "text_1e0");
#endif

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
_Static_assert(sizeof(R3PropDescriptor) == 16, "R3PropDescriptor size");
#endif

extern u8 r3_empty_string_00570fdc[];
extern u8 r3_empty_string_rep_00570fd0[];
extern const char r3_localized_text_name_0049f9b4[];
extern s32 r3_string_decrement_0035c804(u8 *text, s32 decrement);
extern void r3_string_dispose_0038142c(u8 *rep, u8 *scratch);
extern void r3_assert_fail_00257b7c(const char *message);
extern const R3PropertyVtable r3_property_string_vtable_004c99d8;
extern const R3PropertyVtable r3_property_base_004c9990;
extern void r3_localized_text_assign_001c7fdc(R3LocalizedText *member, void *);
extern void r3_localized_text_assign_001c7fd4(R3LocalizedText *member, GT_PTR32(u8) *text_slot);
extern void r3_localized_text_assign_001c82c4(R3LocalizedText *member, GT_PTR32(u8) *text_slot);
void r3rs_00188f64_read_string_into_member(R3LocalizedStringOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3rs_00189070_read_string_into_member(R3LocalizedStringOwner *self, R3PropertyVisitor *visitor, float fvalue3);
void r3rs_0018921c_read_string_into_member(R3LocalizedStringOwner *self, R3PropertyVisitor *visitor, float fvalue3);
#endif
