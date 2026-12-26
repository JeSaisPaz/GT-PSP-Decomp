/* GT PSP EBOOT 0x0017cf94 - leaf helper */
#include "p2r9g_b05_00.h"
void fn_str_mtooltipface_0017cf94(u32 *object, u32 value2, s32 value3, Arg3Object_ea4a06 *object4)
{
  Frame_0017cf94 frame;
  s8 state;
  s32 status;
  u32 result;
  LocalView_p2r9g_b05_00_0017cf94_ptr *object_ptr;
  if (value3 == 0)
  {
    FUN_0017a844(frame.slot_28, value2);
    if (GT_LOAD_P(LocalView_p2r9g_b05_00_NestedView_0017cf94_1, frame.slot_28[0]) == 0)
    {
      FUN_00257b7c(gen_str_0049f400);
      state = '\x04';
    }
    else
    {
      state = GT_LOAD_P(LocalView_p2r9g_b05_00_NestedView_0017cf94_1, frame.slot_28[0])->s8_128;
    }
    if (state == '\0')
    {
      FUN_00281b1c(&frame.slot_30, 0xffffffff);
      if (object != (&frame.slot_30))
      {
        FUN_00257ad8(object, frame.slot_30);
      }
      FUN_002579ec(&frame.slot_30);
    }
    else
    {
      if (GT_LOAD_P(LocalView_p2r9g_b05_00_NestedView_0017cf94_1, frame.slot_28[0]) == 0)
      {
        FUN_00257b7c(gen_str_0049f400);
        result = 0xafb00000;
      }
      else
      {
        result = GT_LOAD_P(LocalView_p2r9g_b05_00_NestedView_0017cf94_1, frame.slot_28[0])->u32_12c;
      }
      FUN_00281b1c(&frame.slot_2c, result);
      if (object != (&frame.slot_2c))
      {
        FUN_00257ad8(object, frame.slot_2c);
      }
      FUN_002579ec(&frame.slot_2c);
    }
  }
  else
  {
    if (value3 != 1)
    {
      return;
    }
    FUN_0017a844(frame.slot_28, value2);
    object_ptr = GT_LOAD_P(LocalView_p2r9g_b05_00_0017cf94_ptr, object4->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049f390);
      status = 0;
    }
    else
    {
      (void) status;
    }
    status = GT_LOAD_FN(Vcall_0017cf94_1, GT_LOAD_P(Vtable_0017cf94_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
    if (status < 0)
    {
      if (GT_LOAD_P(LocalView_p2r9g_b05_00_NestedView_0017cf94_1, frame.slot_28[0]) == 0)
      {
        FUN_00257b7c(gen_str_0049f400);
        ((s8 *) ((__INTPTR_TYPE__) 0x128))[0] = 0;
      }
      else
      {
        GT_LOAD_P(LocalView_p2r9g_b05_00_NestedView_0017cf94_1, frame.slot_28[0])->s8_128 = 0;
      }
    }
    else
    {
      if (GT_LOAD_P(LocalView_p2r9g_b05_00_NestedView_0017cf94_1, frame.slot_28[0]) == 0)
      {
        FUN_00257b7c(gen_str_0049f400);
        ((s8 *) ((__INTPTR_TYPE__) 0x128))[0] = 1;
      }
      else
      {
        GT_LOAD_P(LocalView_p2r9g_b05_00_NestedView_0017cf94_1, frame.slot_28[0])->s8_128 = 1;
      }
      if (GT_LOAD_P(LocalView_p2r9g_b05_00_NestedView_0017cf94_1, frame.slot_28[0]) == 0)
      {
        FUN_00257b7c(gen_str_0049f400);
        ((u32 *) ((__INTPTR_TYPE__) 0x12c))[0] = status;
      }
      else
      {
        GT_LOAD_P(LocalView_p2r9g_b05_00_NestedView_0017cf94_1, frame.slot_28[0])->u32_12c = status;
      }
    }
  }
  FUN_002579ec(frame.slot_28);
  return;
}
