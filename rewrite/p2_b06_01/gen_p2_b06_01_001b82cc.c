/* GT PSP EBOOT 0x001b82cc - leaf helper */
#include "p2_b06_01.h"
void gen_p2_b06_01_001b82cc(Arg0Object_8a3cf8 *object, u32 value2)
{
  Frame_001b82cc frame;
  s32 state;
  s32 word;
  LocalView_p2_b06_01_001b82cc_ptr *object_ptr;
  LocalView_p2_b06_01_001b82cc_tmp3 *item_ptr;
  Vtable_001b82cc_tmp *node_ptr;
  state = object->s32_60 << 0x19;
  if ((-1) < state)
  {
    object->s32_60 = object->s32_60 | 0x40;
    GT_LOAD_FN(Vcall_001b82cc_2, GT_LOAD_P(Vtable_001b82cc_object, object->ptr_0)->ptr_140)(object, gt_ptr_from_u32(value2));
  }
  item_ptr = GT_LOAD_P(LocalView_p2_b06_01_001b82cc_tmp3, object->ptr_44);
  if (item_ptr != 0)
  {
    object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001b82cc_ptr, item_ptr->ptr_c);
    while (1)
    {
      if (object_ptr == 0)
      {
        item_ptr = GT_LOAD_P(LocalView_p2_b06_01_001b82cc_tmp3, item_ptr->ptr_18);
      }
      else
      {
        (void) word;
        while (1)
        {
          GT_LOAD_FN(Vcall_001b82cc_3, GT_LOAD_P(Vtable_001b82cc_ptr, object_ptr->ptr_0)->ptr_158)(object_ptr, value2);
          object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001b82cc_ptr, object_ptr->ptr_54);
          if (object_ptr == 0)
            break;
          (void) word;
        }

        item_ptr = GT_LOAD_P(LocalView_p2_b06_01_001b82cc_tmp3, item_ptr->ptr_18);
      }
      if (item_ptr == 0)
        break;
      object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001b82cc_ptr, item_ptr->ptr_c);
    }

  }
  if (((-1) < state) && ((object->s32_60 & 4U) != 0))
  {
    FUN_00272aa0(&frame.slot_34);
    FUN_00265b3c(frame.slot_38, gen_str_004a1d0c);
    FUN_00277fd0(object, &frame.slot_34, frame.slot_38);
    FUN_00265d68(frame.slot_38);
    if (GT_LOAD_P(LocalView_p2_b06_01_001b82cc_obj1, frame.slot_34) != 0)
    {
      FUN_00272aa0(frame.slot_30);
      FUN_00272aa0(frame.slot_2c);
      frame.slot_40 = value2;
      thunk_FUN_32e0_00257ab8(&frame.slot_3c, &frame.slot_40);
      if (frame.slot_2c != (&frame.slot_3c))
      {
        FUN_00257ad8(frame.slot_2c, frame.slot_3c);
      }
      FUN_002579ec(&frame.slot_3c);
      if (GT_LOAD_P(LocalView_p2_b06_01_001b82cc_obj1, frame.slot_34) == 0)
      {
        FUN_00257b7c(gen_str_004a1ca8);
      }
      node_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(LocalView_p2_b06_01_001b82cc_obj1, frame.slot_34)))[0]);
      GT_LOAD_FN(Vcall_001b82cc_1, node_ptr->ptr_cc)(GT_LOAD_P(LocalView_p2_b06_01_001b82cc_obj1, frame.slot_34), frame.slot_30, 1, frame.slot_2c);
      FUN_002579ec(frame.slot_2c);
      FUN_002579ec(frame.slot_30);
    }
    FUN_002579ec(&frame.slot_34);
  }
  return;
}
