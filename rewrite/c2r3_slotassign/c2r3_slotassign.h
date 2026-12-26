/* GT PSP EBOOT 0x0018d8f4..0x00196ea0 - conditional slot assignment through a type/accessor thunk. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#ifndef C2R3_SLOTASSIGN_H
#define C2R3_SLOTASSIGN_H
#include "../include/gt_types.h"

typedef struct R3SlotObject R3SlotObject;
typedef struct R3SmartSlot { GT_PTR32(R3SlotObject) object_00; } R3SmartSlot;
typedef struct R3HolderTempSlot { GT_PTR32(R3SlotObject) value_00; u8 rest_04[12]; } R3HolderTempSlot;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(R3SmartSlot) == 4, "R3SmartSlot size");
_Static_assert(offsetof(R3HolderTempSlot, value_00) == 0, "R3HolderTempSlot value_00");
_Static_assert(sizeof(R3HolderTempSlot) == 16, "R3HolderTempSlot size");
#endif

extern s32 r3_slot_check_00272f20(R3SlotObject *object, u32 handle);
extern void r3_slot_assign_00257ad8(R3SmartSlot *output, R3SlotObject *object);
extern void r3_slot_temp_init_00272aa0(R3HolderTempSlot *temp);
extern void r3_slot_temp_release_002579ec(R3HolderTempSlot *temp);
extern u32 r3_slot_handle_0018d5fc(void);
u32 r3sa_0018d8f4_slot_assign(R3SmartSlot *output, const R3SmartSlot *input);
extern u32 r3_slot_handle_0018dad8(void);
u32 r3sa_0018dca0_slot_assign(R3SmartSlot *output, const R3SmartSlot *input);
extern u32 r3_slot_handle_0018e2e8(void);
u32 r3sa_0018e754_slot_assign(R3SmartSlot *output, const R3SmartSlot *input);
extern u32 r3_slot_handle_001968f8(void);
u32 r3sa_00196ea0_slot_assign(R3SmartSlot *output, const R3SmartSlot *input);
extern u32 r3_slot_handle_0019e4f0(void);
u32 r3sa_0019e76c_slot_assign(R3SmartSlot *output, const R3SmartSlot *input);

#endif
