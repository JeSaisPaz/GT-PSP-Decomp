/* GT PSP EBOOT 0x00192438..0x0019cbd0 - check the held object against the type thunk and assign it. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#ifndef C2R3_FINDCHECK_H
#define C2R3_FINDCHECK_H
#include "../include/gt_types.h"

typedef struct R3FindObject R3FindObject;
typedef struct R3FindSlot { GT_PTR32(R3FindObject) object_00; } R3FindSlot;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(R3FindSlot) == 4, "R3FindSlot size");
#endif
extern s32 r3_find_check_00272f20(R3FindObject *object, u32 handle);
extern void r3_find_assign_00257ad8(R3FindSlot *destination, R3FindObject *object);
extern u32 r3_find_handle_00191c78(void);
u32 r3fc_00192438_find_check_apply(R3FindSlot *destination, const R3FindSlot *source);
extern u32 r3_find_handle_0019c6d8(void);
u32 r3fc_0019cbd0_find_check_apply(R3FindSlot *destination, const R3FindSlot *source);

#endif
