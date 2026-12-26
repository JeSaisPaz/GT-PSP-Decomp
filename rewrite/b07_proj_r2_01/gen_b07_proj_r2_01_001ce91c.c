/* GT PSP EBOOT 0x001ce91c - leaf helper */
#include "b07_proj_r2_01.h"
void gen_b07_proj_r2_01_001ce91c(Arg0Object_f91150 *value, u32 value2)
{
  Frame_001ce91c frame;
  u8 word;
  s32 state;
  u32 *aux_ptr;
  s32 *temp_ptr;
  LocalView_b07_proj_r2_01_001ce91c_ptr3 *object_ptr;
  u32 *call_ptr;
  s32 status;
  s32 mode;
  FUN_003304e0(gen_arru8_004f1134);
  status = value->s32_198;
  mode = value->s32_19c;
  if (status == mode)
  {
    mode = -1;
  }
  else
  {
    value->s32_19c = status;
  }
  FUN_0033057c(gen_arru8_004f1134);
  state = FUN_001ca09c(value, status);
  if (state != 0)
  {
    thunk_FUN_422e_002943d8(&frame.slot_50, gen_arrs32_004f2ed8);
    state = FUN_23e6_001cbc00(value, status);
    if (state == 0)
    {
      FUN_2251_001cae5c(value, status, 1);
      FUN_2d65_001ca9b8(value, status, 0);
      state = FUN_001cb978(value, status);
      if (state == 0)
      {
        state = value->s32_180;
      }
      else
      {
        state = FUN_23e6_001cb8c8(value, status);
        if (state == 0)
        {
          state = value->s32_180;
        }
        else
        {
          FUN_00294c1c(&frame.slot_54, 1);
          FUN_70d5_00257ad8(&frame.slot_50, frame.slot_54);
          FUN_002579ec(&frame.slot_54);
          aux_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_b07_proj_r2_01_NestedView_001ce91c_1, frame.slot_50)->voidptr_14);
          FUN_00281b1c(&frame.slot_58, status);
          if (aux_ptr != (&frame.slot_58))
          {
            FUN_70d5_00257ad8(aux_ptr, frame.slot_58);
          }
          FUN_002579ec(&frame.slot_58);
          state = value->s32_180;
        }
      }
    }
    else
    {
      state = value->s32_180;
    }
    if ((state != 0) && (GT_LOAD_P(LocalView_b07_proj_r2_01_NestedView_001ce91c_1, frame.slot_50) != 0))
    {
      object_ptr = (void *) (&frame.slot_48);
      do
      {
        temp_ptr = ((void *) object_ptr) + 4;
        FUN_00272aa0(object_ptr);
        object_ptr = (void *) temp_ptr;
      }
      while (temp_ptr != (&frame.slot_40));
      frame.slot_60 = value2;
      thunk_FUN_b3b3_002943d8(&frame.slot_5c, &frame.slot_60);
      if ((&frame.slot_48) != (&frame.slot_5c))
      {
        FUN_00257ad8(&frame.slot_48, frame.slot_5c);
      }
      FUN_4202_002579ec(&frame.slot_5c);
      if (((void *) (&frame.slot_44)) != (&frame.slot_50))
      {
        FUN_b3b3_00257ad8(&frame.slot_44, GT_LOAD_P(LocalView_b07_proj_r2_01_NestedView_001ce91c_1, frame.slot_50));
      }
      FUN_00272aa0(frame.slot_4c);
      object_ptr = GT_LOAD_P(void, value->voidptr_180);
      if (object_ptr == 0)
      {
        FUN_00257b7c(gen_str_004a297c);
        state = 0;
      }
      else
      {
        (void) state;
      }
      GT_LOAD_FN(Vcall_001ce91c_1, GT_LOAD_P(Vtable_001ce91c_ptr3, object_ptr->ptr_0)->ptr_cc)(object_ptr, frame.slot_4c, 2, &frame.slot_48);
      FUN_002579ec(frame.slot_4c);
      for (object_ptr = (void *) (&frame.slot_44); FUN_73c9_002579ec(object_ptr), ((void *) object_ptr) != (&frame.slot_48); object_ptr = ((void *) object_ptr) + (-4))
      {
      }

    }
    if ((value->s32_184 != 0) && (mode != status))
    {
      aux_ptr = (void *) (&frame.slot_48);
      do
      {
        call_ptr = (u32 *) (((u8 *) aux_ptr) + 4);
        FUN_00272aa0(aux_ptr);
        aux_ptr = call_ptr;
      }
      while (call_ptr != frame.slot_3c);
      frame.slot_68 = value2;
      thunk_FUN_6c6e_002943d8(&frame.slot_64, &frame.slot_68);
      if (((void *) (&frame.slot_48)) != (&frame.slot_64))
      {
        FUN_00257ad8(&frame.slot_48, frame.slot_64);
      }
      FUN_002579ec(&frame.slot_64);
      FUN_00281b1c(&frame.slot_6c, status);
      if ((&frame.slot_44) != (&frame.slot_6c))
      {
        FUN_00257ad8(&frame.slot_44, frame.slot_6c);
      }
      FUN_4202_002579ec(&frame.slot_6c);
      FUN_00281b1c(&frame.slot_70, mode);
      if (((void *) (&frame.slot_40)) != (&frame.slot_70))
      {
        FUN_00257ad8(&frame.slot_40, frame.slot_70);
      }
      FUN_002579ec(&frame.slot_70);
      FUN_00272aa0(frame.slot_4c);
      object_ptr = GT_LOAD_P(void, value->voidptr_184);
      if (object_ptr == 0)
      {
        FUN_00257b7c(gen_str_004a297c);
        status = 0;
      }
      else
      {
        (void) status;
      }
      GT_LOAD_FN(Vcall_001ce91c_1, GT_LOAD_P(Vtable_001ce91c_ptr3, object_ptr->ptr_0)->ptr_cc)(object_ptr, frame.slot_4c, 3, &frame.slot_48);
      FUN_002579ec(frame.slot_4c);
      aux_ptr = (void *) (&frame.slot_40);
      do
      {
        FUN_002579ec(aux_ptr);
        word = ((void *) aux_ptr) != (&frame.slot_48);
        aux_ptr = (u32 *) (((u8 *) aux_ptr) + (-4));
      }
      while (word);
    }
    FUN_002579ec(&frame.slot_50);
  }
  return;
}
