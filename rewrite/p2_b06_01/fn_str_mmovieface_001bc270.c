/* GT PSP EBOOT 0x001bc270 - leaf helper */
#include "p2_b06_01.h"
u32 fn_str_mmovieface_001bc270(u32 *object, u32 value2, s32 value3, Arg3Object_4b1fed *object4)
{
  Frame_001bc270 frame;
  s8 state;
  s32 status;
  LocalView_p2_b06_01_001bc270_ptr *object_ptr;
  (void) value2;
  if (value3 < 1)
  {
    FUN_001bae4c(&frame.slot_20, value2);   /* a0 = sp */
    if (GT_LOAD_P(LocalView_p2_b06_01_NestedView_001bc270_1, frame.slot_20) == 0)
    {
      FUN_00257b7c(gen_str_004a1eb4);
      state = 0;
    }
    else
    {
      state = GT_LOAD_P(LocalView_p2_b06_01_NestedView_001bc270_1, frame.slot_20)->s8_243;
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
    FUN_001bae4c(frame.slot_18, value2);   /* a0 = sp+8 */
    if (GT_LOAD_P(LocalView_p2_b06_01_NestedView_001bc270_2, frame.slot_18[0]) == 0)
    {
      FUN_00257b7c(gen_str_004a1eb4);
      object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001bc270_ptr, object4->ptr_0);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001bc270_ptr, object4->ptr_0);
    }
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a1e6c);
    }
    status = GT_LOAD_FN(Vcall_001bc270_1, GT_LOAD_P(Vtable_001bc270_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
    GT_LOAD_P(LocalView_p2_b06_01_NestedView_001bc270_2, frame.slot_18[0])->u8_243 = status != 0;
    return FUN_002579ec(frame.slot_18);
  }
}
