/* GT PSP EBOOT 0x00387630 - leaf helper */
#include "p2r5_b14_00.h"
void p2r5_p2r5_b14_00_00387630(void *value, s32 value2, s32 value3, Arg3Object_ba9da9 *object4)
{
  s32 state;
  u32 word;
  u32 data_word;
  u32 *aux_ptr;
  u32 *temp_ptr;
  LocalView_p2r5_b14_00_00387630_ptr3 *object_ptr;
  Arg3Object_ba9da9 *item_ptr;
  s32 status;
  if (value3 < value2)
  {
    do
    {
      status = (value2 + (-1)) / 2;
      item_ptr = value + (status * 0x18);
      temp_ptr = (void *) (&item_ptr->ptr_8);
      state = FUN_8433_0038672c(GT_LOAD_P(u16, item_ptr->ptr_8), GT_LOAD_P(u16, item_ptr->ptr_c), GT_LOAD_P(u16, object4->ptr_8), GT_LOAD_P(u16, object4->ptr_c));
      object_ptr = value + (value2 * 0x18);
      aux_ptr = ((void *) object_ptr) + 8;
      if (state == 0)
        goto label_1;
      word = item_ptr->u32_4;
      object_ptr->u32_0 = item_ptr->u32_0;
      object_ptr->u32_4 = word;
      if (aux_ptr != temp_ptr)
      {
        FUN_00386d88(aux_ptr, temp_ptr);
      }
      value2 = status;
    }
    while (value3 < status);
    word = object4->u32_0;
  }
  else
  {
    object_ptr = value + (value2 * 0x18);
    aux_ptr = ((void *) object_ptr) + 8;
    label_1:
    word = object4->u32_0;

    temp_ptr = aux_ptr;
    item_ptr = (void *) object_ptr;
  }
  data_word = object4->u32_4;
  item_ptr->u32_0 = word;
  item_ptr->u32_4 = data_word;
  if (((void *) temp_ptr) == (&object4->ptr_8))
  {
    return;
  }
  FUN_00386d88(temp_ptr, &object4->ptr_8);
  return;
}
