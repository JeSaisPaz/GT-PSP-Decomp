/* GT PSP EBOOT 0x0027e864 - leaf helper */
#include "p2_b09_00.h"
void gen_p2_b09_00_0027e864(Arg0Object_2cc3f6 *value, void *value2, u32 *object3)
{
  Frame_0027e864 frame;
  LocalView_p2_b09_00_0027e864_tmp *object_ptr;
  s32 *aux_ptr;
  LocalView_p2_b09_00_0027e864_obj1 *temp_ptr;
  LocalView_p2_b09_00_0027e864_tmp2 *item_ptr;
  Vtable_0027e864_ptr2 *node_ptr;
  GT_STORE_P(frame.slot_3c , (void *) object3);
  FUN_6d07_0027d8a0(&frame.slot_5c, value, value2);
  if (frame.slot_5c == 0)
    goto label_1;
  GT_STORE_P(frame.slot_40 , (void *) (&value->ptr_14));
  object_ptr = FUN_a011_004247ac(&value->ptr_14, &frame.slot_5c);
  if ((((void *) value) + 0x18) == object_ptr)
  {
    label_2:
    FUN_73c9_00272aa0(frame.slot_60);

    thunk_FUN_422e_00272abc(frame.slot_54, &frame.slot_5c);
    thunk_FUN_6c6e_00272abc(frame.slot_50, frame.slot_60);
    object_ptr = FUN_00424d70(GT_LOAD_P(LocalView_p2_b09_00_0027e864_tmp, frame.slot_40), object_ptr, frame.slot_54);
    FUN_002579ec(frame.slot_50);
    FUN_002579ec(frame.slot_54);
    FUN_002579ec(frame.slot_60);
  }
  else
  {
    item_ptr = GT_LOAD_P(LocalView_p2_b09_00_0027e864_tmp2, value->ptr_14);
    FUN_00272aa0(&frame.slot_58);
    temp_ptr = (void *) (&frame.slot_4c);
    do
    {
      aux_ptr = ((void *) temp_ptr) + 4;
      FUN_00272aa0(temp_ptr);
      temp_ptr = (void *) aux_ptr;
    }
    while (aux_ptr != (&frame.slot_44));
    if ((&frame.slot_4c) != (&frame.slot_5c))
    {
      FUN_56a5_00257ad8(&frame.slot_4c, frame.slot_5c);
    }
    if ((&frame.slot_48) == (&object_ptr->s32_10))
    {
      temp_ptr = GT_LOAD_P(LocalView_p2_b09_00_0027e864_obj1, item_ptr->ptr_2c);
    }
    else
    {
      FUN_56a5_00257ad8(&frame.slot_48, object_ptr->s32_10);
      temp_ptr = GT_LOAD_P(LocalView_p2_b09_00_0027e864_obj1, item_ptr->ptr_2c);
    }
    if (temp_ptr == 0)
    {
      FUN_00257b7c(gen_str_004ad5a0);
      item_ptr = 0;
    }
    node_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) temp_ptr)[0]);
    GT_LOAD_FN(Vcall_0027e864_1, node_ptr->ptr_cc)(temp_ptr, &frame.slot_58, 2, &frame.slot_4c);
    if (GT_LOAD_P(LocalView_p2_b09_00_0027e864_tmp2, frame.slot_58) == 0)
    {
      FUN_00257b7c(gen_str_004ad5a0);
      item_ptr = 0;
    }
    node_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2_b09_00_0027e864_tmp2, frame.slot_58))[0]);
    item_ptr = (void *) GT_LOAD_FN(Vcall_0027e864_2, node_ptr->ptr_30)(GT_LOAD_P(LocalView_p2_b09_00_0027e864_tmp2, frame.slot_58));
    for (temp_ptr = (void *) (&frame.slot_48); FUN_73c9_002579ec(temp_ptr), ((void *) temp_ptr) != (&frame.slot_4c); temp_ptr = ((void *) temp_ptr) + (-4))
    {
    }

    FUN_002579ec(&frame.slot_58);
    if (item_ptr != 0)
      goto label_2;
  }
  if (((void *) (((u8 *) object_ptr) + 0x14)) != GT_LOAD_P(LocalView_p2_b09_00_NestedView_0027e864_1, frame.slot_3c))
  {
    FUN_00257ad8((LocalView_p2_b09_00_0027e864_tmp *) (((u8 *) object_ptr) + 0x14), GT_LOAD_P(LocalView_p2_b09_00_NestedView_0027e864_1, frame.slot_3c)->u32_0);
  }
  label_1:
  FUN_4218_002579ec(&frame.slot_5c);

  return;
}
