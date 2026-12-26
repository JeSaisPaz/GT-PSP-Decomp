/* GT PSP EBOOT 0x001e378c - leaf helper */
#include "p2r9g_b07_00.h"
void p2r9g_p2r9g_b07_00_001e378c(Arg0Object_c2d8c0 *value, void *value2, s32 value3, s32 *object4)
{
  Frame_001e378c frame;
  LocalView_p2r9g_b07_00_001e378c_tmp *object_ptr;
  u32 result;
  u32 word;
  s32 call_result;
  FUN_003304e0(gen_arru8_004f175c);
  if (((((s32) ((__UINTPTR_TYPE__) value2)) < 0) || ((call_result = FUN_192f_001e2b00(value), ((s32) (((u32) call_result))) <= ((s32) (((u32) ((__UINTPTR_TYPE__) value2))))))) || ((object_ptr = (void *) FUN_001e1814(value, value2), (*object4) == object_ptr->s32_c)))
  {
    FUN_0033057c(gen_arru8_004f175c);
  }
  else
  {
    FUN_0033057c(gen_arru8_004f175c);
    if ((*object4) != 0)
    {
      thunk_FUN_422e_00165178(frame.slot_2c, object4);
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e378c_tmp, frame.slot_2c[0]);
      if (GT_LOAD_P(LocalView_p2r9g_b07_00_001e378c_tmp, frame.slot_2c[0]) == 0)
      {
        FUN_00257b7c(gen_str_004a3a08);
      }
      FUN_6c6e_001b66cc(object_ptr, ((void *) value) + 0xe8);
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e378c_tmp, frame.slot_2c[0]);
      if (GT_LOAD_P(LocalView_p2r9g_b07_00_001e378c_tmp, frame.slot_2c[0]) == 0)
      {
        FUN_00257b7c(gen_str_004a3a08);
      }
      result = FUN_001e2e60(value, value2);
      FUN_001647d8(object_ptr, result);
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e378c_tmp, frame.slot_2c[0]);
      if (GT_LOAD_P(LocalView_p2r9g_b07_00_001e378c_tmp, frame.slot_2c[0]) == 0)
      {
        FUN_00257b7c(gen_str_004a3a08);
      }
      result = FUN_001e2c80(value, value2);
      FUN_00164850(object_ptr, result);
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e378c_tmp, frame.slot_2c[0]);
      if (GT_LOAD_P(LocalView_p2r9g_b07_00_001e378c_tmp, frame.slot_2c[0]) == 0)
      {
        FUN_00257b7c(gen_str_004a3a08);
        word = 0xae028504;
      }
      else
      {
        word = GT_LOAD_P(LocalView_p2r9g_b07_00_001e378c_tmp, frame.slot_2c[0])->u32_60;
      }
      object_ptr->u32_60 = word | 8;
      if (value3 != 0)
      {
        if (GT_LOAD_P(LocalView_p2r9g_b07_00_001e378c_tmp, frame.slot_2c[0]) == 0)
        {
          FUN_00257b7c(gen_str_004a3a08);
        }
        FUN_001b6a60(GT_LOAD_P(LocalView_p2r9g_b07_00_001e378c_tmp, frame.slot_2c[0]), value3);
      }
      FUN_002579ec(frame.slot_2c);
    }
    thunk_FUN_f217_00165188(&frame.slot_30, gen_arrs32_004f2ed8);
    FUN_003304e0(gen_arru8_004f175c);
    object_ptr = (void *) FUN_001e1814(value, value2);
    if ((&frame.slot_30) != (&object_ptr->s32_c))
    {
      FUN_00257ad8(&frame.slot_30, object_ptr->u32_c);
    }
    object_ptr = (void *) FUN_001e1814(value, value2);
    if (object4 == (&object_ptr->s32_c))
    {
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e378c_tmp, value->ptr_19c);
    }
    else
    {
      FUN_f599_00257ad8(&object_ptr->s32_c, *object4);
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e378c_tmp, value->ptr_19c);
    }
    if (value2 == object_ptr)
    {
      value->u32_1d8 = 1;
    }
    FUN_0033057c(gen_arru8_004f175c);
    if (frame.slot_30 != 0)
    {
      if (value3 != 0)
      {
        FUN_8cdc_fixb69f29_001b64d8(frame.slot_30, value3);
      }
      if (frame.slot_30 == 0)
      {
        FUN_00257b7c(gen_str_004a3a08);
      }
      FUN_caf3_001b66cc(frame.slot_30, 0);
    }
    FUN_4202_002579ec(&frame.slot_30);
  }
  return;
}
