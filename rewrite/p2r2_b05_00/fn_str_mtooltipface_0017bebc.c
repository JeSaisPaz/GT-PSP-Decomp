/* GT PSP EBOOT 0x0017bebc - leaf helper */
#include "p2r2_b05_00.h"
u32 fn_str_mtooltipface_0017bebc(u32 *object, u32 value2, s32 value3, Arg3Object_e6e805 *object4)
{
  Frame_0017bebc frame;
  u32 result;
  s32 word;
  LocalView_p2r2_b05_00_0017bebc_ptr *object_ptr;
  if (value3 < 1)
  {
    FUN_70d5_0017a844(&frame.slot_20, value2);
    if (GT_LOAD_P(LocalView_p2r2_b05_00_NestedView_0017bebc_1, frame.slot_20) == 0)
    {
      FUN_00257b7c(gen_str_0049f400);
      result = 0xc11da74;
    }
    else
    {
      result = GT_LOAD_P(LocalView_p2r2_b05_00_NestedView_0017bebc_1, frame.slot_20)->u32_1ec;
    }
    FUN_00281b1c(&frame.slot_1c, result);
    if (object != (&frame.slot_1c))
    {
      FUN_00257ad8(object, frame.slot_1c);
    }
    FUN_002579ec(&frame.slot_1c);
    return FUN_002579ec(&frame.slot_20);
  }
  else
  {
    FUN_70d5_0017a844(frame.slot_18, value2);
    if (GT_LOAD_P(LocalView_p2r2_b05_00_NestedView_0017bebc_1, frame.slot_18[0]) == 0)
    {
      FUN_00257b7c(gen_str_0049f400);
      object_ptr = GT_LOAD_P(LocalView_p2r2_b05_00_0017bebc_ptr, object4->ptr_0);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_p2r2_b05_00_0017bebc_ptr, object4->ptr_0);
    }
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049f390);
      word = 0;
    }
    else
    {
      word = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_0017bebc_ptr, object_ptr->ptr_0);
    }
    result = GT_LOAD_FN(Vcall_0017bebc_1, GT_LOAD_P(Vtable_0017bebc_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
    GT_LOAD_P(LocalView_p2r2_b05_00_NestedView_0017bebc_1, frame.slot_18[0])->u32_1ec = result;
    return FUN_002579ec(frame.slot_18);
  }
}
