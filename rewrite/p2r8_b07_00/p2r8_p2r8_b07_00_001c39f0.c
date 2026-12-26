/* GT PSP EBOOT 0x001c39f0 - leaf helper */
#include "p2r8_b07_00.h"
void p2r8_p2r8_b07_00_001c39f0(Arg0Object_37f73c *value, u32 value2, Arg2Object_111c41 *value3, void *value4)
{
  Frame_001c39f0 frame;
  void *aux_ptr;
  u32 result;
  LocalView_p2r8_b07_00_001c39f0_tmp3 *object_ptr;
  LocalView_p2r8_b07_00_001c39f0_tmp4 *item_ptr;
  u8 *temp_ptr;
  u64 call_result;
  void *call_ptr;
  s32 state;
  call_ptr = FUN_91c7_00277db0(value3);
  FUN_422e_00384f44(&frame.slot_84, value4);
  result = FUN_9c7e_00331f60(call_ptr);
  fn_str_basic_string_append_003ead1c(&frame.slot_84, call_ptr, result);
  state = FUN_001c32a0(value, &frame.slot_84);
  if (state == 0)
  {
    FUN_001b6c14(&frame.slot_80);
    GT_STORE_P(frame.slot_8c , value3);
    thunk_FUN_00257ab8(&frame.slot_88, &frame.slot_8c);
    FUN_00257ad8(&frame.slot_80, frame.slot_88);
    FUN_002579ec(&frame.slot_88);
    if (GT_LOAD_P(LocalView_p2r8_b07_00_NestedView_001c39f0_1, frame.slot_80) != 0)
    {
      GT_LOAD_P(LocalView_p2r8_b07_00_NestedView_001c39f0_1, frame.slot_80)->u32_60 = GT_LOAD_P(LocalView_p2r8_b07_00_NestedView_001c39f0_1, frame.slot_80)->u32_60 & 0xffffffef;
      temp_ptr = frame.slot_68;
      if ((value2 & 0x24) == 4)
      {
        temp_ptr = frame.slot_60;
        aux_ptr = GT_LOAD_P(void, value->voidptr_2c);
        frame.slot_64 = value2;
        thunk_FUN_00257a78(temp_ptr, &frame.slot_80);
        FUN_00384f44(&frame.slot_50, &frame.slot_84);
        frame.slot_4c = frame.slot_64;
        thunk_FUN_00257a78(frame.slot_48, temp_ptr);
        call_result = FUN_003fd1a0(aux_ptr, &frame.slot_50);
        frame.slot_74 = (u32) call_result;
        frame.slot_3c = (((u32) frame.slot_3c) & 4294967040u) | ((((u32) ((u8) (((u64) call_result) >> 0x20))) & 255) << 0);
        frame.slot_70 = (u8) frame.slot_3c;
        frame.slot_40 = frame.slot_74;
        frame.slot_3c = (s32) (((u64) call_result) >> 0x20);
        FUN_002579ec(frame.slot_48);
        if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_50), gen_arru8_00570fd0))
        {
          FUN_0038142c(GT_LOAD_P(u8, frame.slot_50) + (-0xc), frame.slot_8e);
        }
      }
      else
      {
        frame.slot_6c = value2;
        thunk_FUN_00257a78(temp_ptr, &frame.slot_80);
        FUN_00384f44(&frame.slot_5c, &frame.slot_84);
        frame.slot_58 = frame.slot_6c;
        thunk_FUN_00257a78(frame.slot_54, temp_ptr);
        call_result = FUN_003fd1a0(((void *) value) + 0x14, &frame.slot_5c);
        frame.slot_7c = (u32) call_result;
        frame.slot_3c = (((u32) frame.slot_3c) & 4294967040u) | ((((u32) ((u8) (((u64) call_result) >> 0x20))) & 255) << 0);
        frame.slot_78 = (u8) frame.slot_3c;
        frame.slot_40 = frame.slot_7c;
        frame.slot_3c = (s32) (((u64) call_result) >> 0x20);
        FUN_002579ec(frame.slot_54);
        if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_5c), gen_arru8_00570fd0))
        {
          FUN_0038142c(GT_LOAD_P(u8, frame.slot_5c) + (-0xc), &frame.slot_8f);
        }
      }
      FUN_002579ec(temp_ptr);
    }
    FUN_002579ec(&frame.slot_80);
  }
  fn_str_basic_string_append_003ead1c(&frame.slot_84, gen_arru8_004a25f0, 2);
  object_ptr = GT_LOAD_P(LocalView_p2r8_b07_00_001c39f0_tmp3, value3->ptr_44);
  if (object_ptr != 0)
  {
    item_ptr = GT_LOAD_P(LocalView_p2r8_b07_00_001c39f0_tmp4, object_ptr->ptr_c);
    while (1)
    {
      if (item_ptr == 0)
      {
        object_ptr = GT_LOAD_P(LocalView_p2r8_b07_00_001c39f0_tmp3, object_ptr->ptr_18);
      }
      else
      {
        do
        {
          p2r8_p2r8_b07_00_001c39f0(value, value2 | 8, (void *) item_ptr, (void *) (&frame.slot_84));
          item_ptr = GT_LOAD_P(LocalView_p2r8_b07_00_001c39f0_tmp4, item_ptr->ptr_54);
        }
        while (item_ptr != 0);
        object_ptr = GT_LOAD_P(LocalView_p2r8_b07_00_001c39f0_tmp3, object_ptr->ptr_18);
      }
      if (object_ptr == 0)
        break;
      item_ptr = GT_LOAD_P(LocalView_p2r8_b07_00_001c39f0_tmp4, object_ptr->ptr_c);
    }

  }
  if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_84), gen_arru8_00570fd0))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_84) + (-0xc), &frame.slot_90);
  }
  return;
}
