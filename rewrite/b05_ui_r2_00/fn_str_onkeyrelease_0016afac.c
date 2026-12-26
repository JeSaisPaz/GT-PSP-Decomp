/* GT PSP EBOOT 0x0016afac - leaf helper */
#include "b05_ui_r2_00.h"
u32 fn_str_onkeyrelease_0016afac(Arg0Object_661edb *value, u32 value2, u32 value3)
{
  Frame_0016afac frame;
  u8 word;
  u32 data_word;
  u32 result;
  u32 *aux_ptr;
  u32 *temp_ptr;
  Vtable_0016afac_tmp2 *object_ptr;
  if ((value->u32_60 & 4) == 0)
  {
    data_word = value->u32_e0;
  }
  else
  {
    data_word = value->u32_e0;
    if (((s32) data_word) < 0)
    {
      FUN_00272aa0(&frame.slot_3c);
      FUN_00265b3c(frame.slot_40, gen_str_0049eaf0);
      FUN_00277fd0(value, &frame.slot_3c, frame.slot_40);
      FUN_00265d68(frame.slot_40);
      if (GT_LOAD_P(LocalView_b05_ui_r2_00_0016afac_obj2, frame.slot_3c) != 0)
      {
        FUN_00272aa0(&frame.slot_38);
        temp_ptr = &frame.slot_34;
        do
        {
          aux_ptr = (u32 *) (((u8 *) temp_ptr) + 4);
          FUN_00272aa0(temp_ptr);
          temp_ptr = aux_ptr;
        }
        while (frame.slot_2c != aux_ptr);
        frame.slot_48 = value2;
        thunk_FUN_6c6e_00272aac(&frame.slot_44, &frame.slot_48);
        if ((&frame.slot_34) != (&frame.slot_44))
        {
          FUN_70d5_00257ad8(&frame.slot_34, frame.slot_44);
        }
        FUN_002579ec(&frame.slot_44);
        frame.slot_50 = value3;
        thunk_FUN_6c6e_00272aac(&frame.slot_4c, &frame.slot_50);
        if ((&frame.slot_30) != (&frame.slot_4c))
        {
          FUN_70d5_00257ad8(&frame.slot_30, frame.slot_4c);
        }
        FUN_002579ec(&frame.slot_4c);
        if (GT_LOAD_P(LocalView_b05_ui_r2_00_0016afac_obj2, frame.slot_3c) == 0)
        {
          FUN_00257b7c(gen_str_0049e878);
        }
        object_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(LocalView_b05_ui_r2_00_0016afac_obj2, frame.slot_3c)))[0]);
        GT_LOAD_FN(Vcall_0016afac_2, object_ptr->ptr_cc)(GT_LOAD_P(LocalView_b05_ui_r2_00_0016afac_obj2, frame.slot_3c), &frame.slot_38, 2, &frame.slot_34);
        if (GT_LOAD_P(LocalView_b05_ui_r2_00_0016afac_obj1, frame.slot_38) != 0)
        {
          temp_ptr = &frame.slot_30;
          result = GT_LOAD_FN(Vcall_0016afac_1, GT_LOAD_P(Vtable_0016afac_obj1, GT_LOAD_P(LocalView_b05_ui_r2_00_0016afac_obj1, frame.slot_38)->ptr_0)->ptr_3c)(GT_LOAD_P(LocalView_b05_ui_r2_00_0016afac_obj1, frame.slot_38));
          do
          {
            FUN_002579ec(temp_ptr);
            word = (&frame.slot_34) != temp_ptr;
            temp_ptr = (u32 *) (((u8 *) temp_ptr) + (-4));
          }
          while (word);
          FUN_002579ec(&frame.slot_38);
          FUN_002579ec(&frame.slot_3c);
          return result;
        }
        for (temp_ptr = &frame.slot_30; FUN_73c9_002579ec(temp_ptr), temp_ptr != (&frame.slot_34); temp_ptr = (u32 *) (((u8 *) temp_ptr) + (-4)))
        {
        }

        FUN_002579ec(&frame.slot_38);
      }
      FUN_002579ec(&frame.slot_3c);
      return 0;
    }
  }
  value->u32_e0 = data_word & 0x7fffffff;
  return 0;
}
