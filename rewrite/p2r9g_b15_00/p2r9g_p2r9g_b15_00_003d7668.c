/* GT PSP EBOOT 0x003d7668 - leaf helper */
#include "p2r9g_b15_00.h"
void p2r9g_p2r9g_b15_00_003d7668(void *value, void *value2, s32 value3, u32 value4, u32 value5, u32 value6)
{
  (void) value4;
  u32 word;
  u32 data_word;
  LocalView_p2r9g_b15_00_003d7668_ptr2 *object_ptr;
  void *aux_ptr;
  LocalView_p2r9g_b15_00_003d7668_ptr2 *item_ptr;
  u32 field_value;
  u8 *cursor;
  LocalView_p2r9g_b15_00_003d7668_ptr2 *node_ptr;
  cursor = (u8 *) ((__INTPTR_TYPE__) ((((s32) ((__INTPTR_TYPE__) value2)) * 2) + 2));
  aux_ptr = value2;
  if (((u32) ((__UINTPTR_TYPE__) cursor)) < ((u32) value3))
  {
    do
    {
      item_ptr = value + (((s32) ((__INTPTR_TYPE__) cursor)) * 8);
      node_ptr = (((s32) ((__INTPTR_TYPE__) aux_ptr)) * 8) + value;
      if (((s32) item_ptr->u32_4) < ((s32) ((u32 *) item_ptr)[-1]))
      {
        label_1:
        aux_ptr = cursor + (-1);

        item_ptr = value + (((s32) ((__INTPTR_TYPE__) aux_ptr)) * 8);
        word = item_ptr->u32_0;
      }
      else
      {
        aux_ptr = cursor;
        if (((u32 *) item_ptr)[-1] == item_ptr->u32_4)
        {
          if (item_ptr->u32_0 < ((u32 *) item_ptr)[-2])
            goto label_1;
          word = item_ptr->u32_0;
        }
        else
        {
          word = item_ptr->u32_0;
        }
      }
      data_word = item_ptr->u32_4;
      cursor = (u8 *) ((__INTPTR_TYPE__) ((((s32) ((__INTPTR_TYPE__) aux_ptr)) * 2) + 2));
      node_ptr->u32_0 = word;
      node_ptr->u32_4 = data_word;
    }
    while (((u32) ((__UINTPTR_TYPE__) cursor)) < ((u32) value3));
  }
  if (((u32) value3) == ((u32) ((__UINTPTR_TYPE__) cursor)))
  {
    cursor = (value3 * 8) + value;
    field_value = *((u32 *) (cursor + (-4)));
    object_ptr = (((s32) ((__INTPTR_TYPE__) aux_ptr)) * 8) + value;
    object_ptr->u32_0 = *((u32 *) (cursor + (-8)));
    object_ptr->u32_4 = field_value;
    aux_ptr = (void *) ((__INTPTR_TYPE__) (value3 + (-1)));
  }
  FUN_003d7598(value, aux_ptr, value2, 0, value5, value6);
  return;
}
