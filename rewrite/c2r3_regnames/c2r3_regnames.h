/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
/* GT PSP EBOOT 0x00186958..0x0019d440 - register a class's script name list after its base registration.
 * Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#ifndef C2R3_REGNAMES_H
#define C2R3_REGNAMES_H
#include "../include/gt_types.h"

typedef struct R3RegisteredObject R3RegisteredObject;
typedef struct R3NameNode {
    GT_PTR32(const char) name_00;
    u8 pad_04[8];
    GT_PTR32(struct R3NameNode) next_0c;
} R3NameNode;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R3NameNode, name_00) == 0, "R3NameNode name_00");
_Static_assert(offsetof(R3NameNode, next_0c) == 0x0c, "R3NameNode next_0c");
#endif

/* pair<string, node *> as inserted into the class's name map */
typedef struct R3NamePair {
    GT_PTR32(u8) text;
    GT_PTR32(R3NameNode) node;
} R3NamePair;
_Static_assert(offsetof(R3NamePair, node) == 4, "R3NamePair node");

extern u8 r3_empty_string_rep_00570fd0[];
extern s32 r3_string_decrement_0035c804(u8 *text, s32 decrement);
extern void r3_string_dispose_0038142c(u8 *rep, u8 *scratch);
extern void r3_string_construct_00381eb8(GT_PTR32(u8) *out, const char *text, u8 *scratch);
extern void r3_string_copy_00384f44(GT_PTR32(u8) *out, GT_PTR32(u8) *source);
extern u64 r3_name_insert_003e5d90(R3RegisteredObject *self, R3NamePair *entry);
extern void r3_register_base_00167f44(R3RegisteredObject *self);
extern R3NameNode *r3_name_list_first_003ebcdc(u32 none);
void r3_rn_00186958_register_names(R3RegisteredObject *self);
extern void r3_register_base_001918a0(R3RegisteredObject *self);
extern R3NameNode *r3_name_list_first_003ec87c(u32 none);
void r3_rn_0018c8d8_register_names(R3RegisteredObject *self);
extern void r3_register_base_00209f1c(R3RegisteredObject *self);
extern R3NameNode *r3_name_list_first_003ec960(u32 none);
void r3_rn_001900bc_register_names(R3RegisteredObject *self);
extern void r3_register_base_001fec2c(R3RegisteredObject *self);
extern R3NameNode *r3_name_list_first_003eca48(u32 none);
void r3_rn_001918a0_register_names(R3RegisteredObject *self);
extern void r3_register_base_001fec2c(R3RegisteredObject *self);
extern R3NameNode *r3_name_list_first_003ef46c(u32 none);
void r3_rn_0019704c_register_names(R3RegisteredObject *self);
extern void r3_register_base_00209f1c(R3RegisteredObject *self);
extern R3NameNode *r3_name_list_first_003f009c(u32 none);
void r3_rn_0019a074_register_names(R3RegisteredObject *self);
extern void r3_register_base_001d4f3c(R3RegisteredObject *self);
extern R3NameNode *r3_name_list_first_003f0688(u32 none);
void r3_rn_0019d31c_register_names(R3RegisteredObject *self);
extern void r3_register_base_001d3be0(R3RegisteredObject *self);
extern R3NameNode *r3_name_list_first_003f06c8(u32 none);
void r3_rn_0019d440_register_names(R3RegisteredObject *self);
#endif
