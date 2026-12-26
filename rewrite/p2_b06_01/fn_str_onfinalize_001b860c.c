/* GT PSP EBOOT 0x001b860c - leaf helper */
#include "p2_b06_01.h"
void fn_str_onfinalize_001b860c(Arg0Object_da2201 *object, u32 value2)
{
  Frame_001b860c frame;
  s32 state;
  s32 word;
  u32 *aux_ptr;
  u32 *temp_ptr;
  LocalView_p2_b06_01_001b860c_ptr3 *object_ptr;
  LocalView_p2_b06_01_001b860c_tmp3 *item_ptr;
  Vtable_001b860c_tmp3 *node_ptr;
  state = object->s32_60 << 0x18;
  if (state < 0)
  {
    if ((object->s32_60 & 4U) == 0)
    {
      item_ptr = GT_LOAD_P(LocalView_p2_b06_01_001b860c_tmp3, object->ptr_44);
      goto label_1;
    }
    FUN_00272aa0(&frame.slot_44);
    FUN_00265b3c(frame.slot_48, gen_str_004a1d20);
    FUN_00277fd0(object, &frame.slot_44, frame.slot_48);
    FUN_00265d68(frame.slot_48);
    if (GT_LOAD_P(LocalView_p2_b06_01_001b860c_obj1, frame.slot_44) != 0)
    {
      FUN_00272aa0(frame.slot_40);
      temp_ptr = &frame.slot_3c;
      do
      {
        aux_ptr = (u32 *) (((u8 *) temp_ptr) + 4);
        FUN_00272aa0(temp_ptr);
        temp_ptr = aux_ptr;
      }
      while (aux_ptr != (&frame.slot_34));
      frame.slot_50 = value2;
      thunk_FUN_6c6e_00272aac(&frame.slot_4c, &frame.slot_50);
      if ((&frame.slot_3c) != (&frame.slot_4c))
      {
        FUN_00257ad8(&frame.slot_3c, frame.slot_4c);
      }
      FUN_002579ec(&frame.slot_4c);
      if (GT_LOAD_P(LocalView_p2_b06_01_001b860c_obj1, frame.slot_44) == 0)
      {
        FUN_00257b7c(gen_str_004a1ca8);
        item_ptr = 0;
      }
      else
      {
        node_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2_b06_01_001b860c_obj1, frame.slot_44)->voidptr_0);
      }
      GT_LOAD_FN(Vcall_001b860c_1, node_ptr->ptr_cc)(GT_LOAD_P(LocalView_p2_b06_01_001b860c_obj1, frame.slot_44), frame.slot_40, 1, &frame.slot_3c);
      for (temp_ptr = &frame.slot_38; FUN_73c9_002579ec(temp_ptr), temp_ptr != (&frame.slot_3c); temp_ptr = (u32 *) (((u8 *) temp_ptr) + (-4)))
      {
      }

      FUN_002579ec(frame.slot_40);
    }
    FUN_002579ec(&frame.slot_44);
  }
  item_ptr = GT_LOAD_P(LocalView_p2_b06_01_001b860c_tmp3, object->ptr_44);
  label_1:
  if (item_ptr != 0)
  {
    object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001b860c_ptr3, item_ptr->ptr_c);
    while (1)
    {
      if (object_ptr == 0)
      {
        item_ptr = GT_LOAD_P(LocalView_p2_b06_01_001b860c_tmp3, item_ptr->ptr_18);
      }
      else
      {
        (void) word;
        while (1)
        {
          GT_LOAD_FN(Vcall_001b860c_2, GT_LOAD_P(Vtable_001b860c_ptr3, object_ptr->ptr_0)->ptr_164)(object_ptr, value2);
          object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001b860c_ptr3, object_ptr->ptr_54);
          if (object_ptr == 0)
            break;
          (void) word;
        }

        item_ptr = GT_LOAD_P(LocalView_p2_b06_01_001b860c_tmp3, item_ptr->ptr_18);
      }
      if (item_ptr == 0)
        break;
      object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001b860c_ptr3, item_ptr->ptr_c);
    }

  }

  if (state < 0)
  {
    object->s32_60 = object->s32_60 & 0xffffff7f;
    GT_LOAD_FN(Vcall_001b860c_2, GT_LOAD_P(Vtable_001b860c_object, object->ptr_0)->ptr_14c)(object, value2);
  }
  return;
}
