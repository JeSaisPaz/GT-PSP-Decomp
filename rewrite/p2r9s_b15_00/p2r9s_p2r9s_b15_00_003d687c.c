/* GT PSP EBOOT 0x003d687c - leaf helper */
#include "p2r9s_b15_00.h"
void p2r9s_p2r9s_b15_00_003d687c(void *value, void *value2, s32 value3, Arg3Object_cd63f9 *object4, u8 value5)
{
  Frame_003d687c frame = {0}; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  s32 state;
  LocalView_p2r9s_b15_00_003d687c_ptr2 *object_ptr;
  LocalView_p2r9s_b15_00_003d687c_ptr2 *item_ptr = 0; /* original s0 is unwritten if the loop is skipped; 0 matches the allowed deterministic choice. */
  u8 *cursor;
  void *aux_ptr;
  void *temp_ptr;
  cursor = (u8 *) ((__INTPTR_TYPE__) ((((s32) ((__INTPTR_TYPE__) value2)) * 2) + 2));
  frame.slot_4c = object4->u32_4;
  frame.slot_50 = object4->u32_0;
  temp_ptr = value2;
  frame.slot_40 = value5;
  if (((s32) (((u32) ((__UINTPTR_TYPE__) cursor)))) < ((s32) (((u32) value3))))
  {
    do
    {
      item_ptr = value + (((s32) ((__INTPTR_TYPE__) cursor)) * 8);
      aux_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_0);
      state = FUN_00331fd8(aux_ptr, ((u32 *) item_ptr)[-2]);
      object_ptr = (((s32) ((__INTPTR_TYPE__) temp_ptr)) * 8) + value;
      temp_ptr = cursor;
      if (state < 0)
      {
        temp_ptr = cursor + (-1);
        item_ptr = value + (((s32) ((__INTPTR_TYPE__) temp_ptr)) * 8);
        aux_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_0);
      }
      cursor = (u8 *) ((__INTPTR_TYPE__) ((((s32) ((__INTPTR_TYPE__) temp_ptr)) * 2) + 2));
      object_ptr->u32_4 = item_ptr->u32_4;
      GT_STORE_P(object_ptr->ptr_0 , (void *) aux_ptr);
    }
    while (((s32) (((u32) ((__UINTPTR_TYPE__) cursor)))) < ((s32) (((u32) value3))));
  }
  if (((u32) value3) == ((u32) ((__UINTPTR_TYPE__) cursor)))
  {
    cursor = (value3 * 8) + value;
    aux_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (cursor + (-8))));
    object_ptr = (((s32) ((__INTPTR_TYPE__) temp_ptr)) * 8) + value;
    object_ptr->u32_4 = *((u32 *) (cursor + (-4)));
    temp_ptr = (void *) ((__INTPTR_TYPE__) (value3 + (-1)));
    GT_STORE_P(object_ptr->ptr_0 , (void *) aux_ptr);
  }
  FUN_003d6784(value, temp_ptr, value2, &frame.slot_50, item_ptr);
  return;
}
