/* GT PSP EBOOT 0x003d6784 - leaf helper */
#include "p2r5_b15_00.h"
void p2r5_p2r5_b15_00_003d6784(void *value, s32 value2, s32 value3, Arg3Object_485b89 *object4)
{
  s32 state;
  Arg3Object_485b89 *object_ptr;
  s32 word;
  Arg3Object_485b89 *item_ptr;
  void *aux_ptr;
  void *temp_ptr;
  u32 data_word;
  item_ptr = value + (value2 * 8);
  temp_ptr = GT_LOAD_P(void, object4->voidptr_0);
  data_word = object4->u32_4;
  do
  {
    if (value2 <= value3)
    {
      label_1:
      GT_STORE_P(item_ptr->ptr_0 , temp_ptr);

      item_ptr->u32_4 = data_word;
      return;
    }
    word = (value2 + (-1)) / 2;
    item_ptr = value + (word * 8);
    aux_ptr = GT_LOAD_P(void, item_ptr->voidptr_0);
    state = FUN_aae9_00331fd8(aux_ptr, temp_ptr);
    object_ptr = (value2 * 8) + value;
    if ((-1) < state)
    {
      item_ptr = value + (value2 * 8);
      goto label_1;
    }
    object_ptr->u32_4 = item_ptr->u32_4;
    GT_STORE_P(object_ptr->ptr_0 , aux_ptr);
    value2 = word;
  }
  while (1);
}
