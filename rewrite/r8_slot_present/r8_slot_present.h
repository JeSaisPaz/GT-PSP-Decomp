#ifndef R8_SLOT_PRESENT_H
#define R8_SLOT_PRESENT_H

#include "../include/gt_types.h"

typedef struct R8SpTable {
    u32 reserved;
    GT_PTR32(const u32) slots;
    u32 count;
} R8SpTable;
typedef struct R8SpOwner { GT_PTR32(const R8SpTable) table; } R8SpOwner;
#ifdef __mips__
_Static_assert(sizeof(R8SpOwner) == 4, "R8SpOwner size");
#endif
extern u32 r8_sp_index_003582b0(const u8 *key);

extern const u8 r8_sp_key_0056e1c8[];
extern const u8 r8_sp_key_00573468[];
extern const u8 r8_sp_key_00573484[];
extern const u8 r8_sp_key_0057347c[];
extern const u8 r8_sp_key_00573480[];
extern const u8 r8_sp_key_00573494[];
extern const u8 r8_sp_key_00573488[];
extern const u8 r8_sp_key_0057348c[];
extern const u8 r8_sp_key_00573478[];
extern const u8 r8_sp_key_00573474[];
extern const u8 r8_sp_key_00573470[];
extern const u8 r8_sp_key_0057346c[];

u32 r8_slot_present_0045709c(R8SpOwner *owner);
u32 r8_slot_present_00457124(R8SpOwner *owner);
u32 r8_slot_present_004571ac(R8SpOwner *owner);
u32 r8_slot_present_00457234(R8SpOwner *owner);
u32 r8_slot_present_004572bc(R8SpOwner *owner);
u32 r8_slot_present_00457344(R8SpOwner *owner);
u32 r8_slot_present_004573cc(R8SpOwner *owner);
u32 r8_slot_present_00457454(R8SpOwner *owner);
u32 r8_slot_present_004574dc(R8SpOwner *owner);
u32 r8_slot_present_00457564(R8SpOwner *owner);
u32 r8_slot_present_004575ec(R8SpOwner *owner);
u32 r8_slot_present_00457674(R8SpOwner *owner);

#endif
