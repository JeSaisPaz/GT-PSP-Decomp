/* GT PSP EBOOT 0x001b2408 - leaf helper */
#include "p2r8_b06_00.h"
u32 fn_str_mcancelevent_001b2408(Arg0Object_d1097f *value, u32 value2, Arg2Object_813701 *value3)
{
  Frame_001b2408 frame;
  Vtable_001b2408_tmp *object_ptr;
  u32 result;
  void *aux_ptr;
  s32 state;
  if (value->u8_158 == '\0')
  {
    result = fn_str_onkeypress_0016ad94(value, value2, value3);
    return result;
  }
  aux_ptr = GT_LOAD_P(void, value->voidptr_138);
  state = fn_str_onkeypress_0016ad94(value, value2, value3);
  if (state == 0)
  {
    object_ptr = GT_LOAD_P(void, value3->voidptr_28);
    if ((object_ptr == ((void *) 0xff52)) || (object_ptr == ((void *) 0xff97)))
    {
      FUN_001b1e70(value, 0xffffffff);
      object_ptr = GT_LOAD_P(void, value->voidptr_138);
    }
    else
      if ((object_ptr == ((void *) 0xff54)) || (object_ptr == ((void *) 0xff99)))
    {
      FUN_001b1e70(value, 1);
      object_ptr = GT_LOAD_P(void, value->voidptr_138);
    }
    else
    {
      object_ptr = GT_LOAD_P(void, value->voidptr_138);
    }
  }
  else
  {
    object_ptr = GT_LOAD_P(void, value->voidptr_138);
  }
  if (aux_ptr != object_ptr)
  {
    FUN_001b2244(value, value2);
  }
  state = FUN_6e44_001a6c8c(value2);
  if (state != 0)
  {
    if (value3->s32_28 == 0xff0d)
    {
      result = FUN_0019f130(state);
      FUN_0020dbf0(frame.slot_30, value2, result);
      if (GT_LOAD_P(LocalView_p2r8_b06_00_NestedView_001b2408_1, frame.slot_30[0]) == 0)
      {
        FUN_00257b7c(gen_str_004a192c);
        state = 0;
      }
      else
      {
        state = GT_LOAD_P(LocalView_p2r8_b06_00_NestedView_001b2408_1, frame.slot_30[0])->u32_0;
      }
    }
    else
    {
      if (value3->s32_28 != 0xff1b)
      {
        return 2;
      }
      result = FUN_0019f130(state);
      FUN_00207e48(frame.slot_30, value2, result);
      if (GT_LOAD_P(LocalView_p2r8_b06_00_NestedView_001b2408_1, frame.slot_30[0]) == 0)
      {
        FUN_00257b7c(gen_str_004a193c);
        state = 0;
      }
      else
      {
        object_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r8_b06_00_NestedView_001b2408_1, frame.slot_30[0])->voidptr_0);
      }
    }
    GT_LOAD_FN(Vcall_001b2408_1, GT_LOAD_P(Vtable_001b2408_tmp, *((GT_PTR32(void) *) (void *) (GT_LOAD_P(LocalView_p2r8_b06_00_NestedView_001b2408_1, frame.slot_30[0]))))->ptr_108)(GT_LOAD_P(LocalView_p2r8_b06_00_NestedView_001b2408_1, frame.slot_30[0]));
    FUN_002579ec(frame.slot_30);
  }
  return 2;
}
