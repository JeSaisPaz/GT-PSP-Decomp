/* GT PSP EBOOT 0x001bc538 - leaf helper */
#include "p2r9g_b06_00.h"
u32 fn_str_mmovieface_001bc538(u32 *object, u32 value2, s32 value3, Arg3Object_1e6f43 *object4)
{
  Frame_001bc538 frame;
  s8 state;
  s32 status;
  LocalView_p2r9g_b06_00_001bc538_ptr *object_ptr;
  if (value3 < 1)
  {
    FUN_001bae4c(&frame.slot_20, gt_ptr_from_u32(value2));
    if (GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001bc538_1, frame.slot_20) == 0)
    {
      FUN_00257b7c(gen_str_004a1eb4);
      state = 0;
    }
    else
    {
      state = GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001bc538_1, frame.slot_20)->s8_260;
    }
    FUN_00281b1c(&frame.slot_1c, state != '\0');
    if (object != (&frame.slot_1c))
    {
      FUN_00257ad8(object, frame.slot_1c);
    }
    FUN_002579ec(&frame.slot_1c);
    return FUN_002579ec(&frame.slot_20);
  }
  else
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_001bc538_ptr, object4->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a1e6c);
      status = 0;
    }
    else
    {
      (void) status;
    }
    status = GT_LOAD_FN(Vcall_001bc538_1, GT_LOAD_P(Vtable_001bc538_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
    FUN_70d5_001bae4c(frame.slot_18, value2);
    if (GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001bc538_2, frame.slot_18[0]) == 0)
    {
      FUN_00257b7c(gen_str_004a1eb4);
      ((s8 *) ((__INTPTR_TYPE__) 0x260))[0] = status != 0;
    }
    else
    {
      GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001bc538_2, frame.slot_18[0])->u8_260 = status != 0;
    }
    return FUN_002579ec(frame.slot_18);
  }
}
