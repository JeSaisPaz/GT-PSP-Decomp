/* GT PSP EBOOT 0x001bae8c - leaf helper */
#include "p2_b06_01.h"
u32 fn_str_mmovieface_001bae8c(u32 value, u32 value2, s32 value3, Arg3Object_f43f15 *object4)
{
  Frame_001bae8c frame;
  s32 state;
  LocalView_p2_b06_01_001bae8c_ptr *object_ptr;
  u8 word;
  (void) value;
  word = 1;
  if (0 < value3)
  {
    object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001bae8c_ptr, object4->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a1e6c);
    }
    state = GT_LOAD_FN(Vcall_001bae8c_1, GT_LOAD_P(Vtable_001bae8c_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
    word = state != 0;
  }
  FUN_001bae4c(frame.slot_20, value2);
  if (GT_LOAD_P(LocalView_p2_b06_01_NestedView_001bae8c_1, frame.slot_20[0]) == 0)
  {
    FUN_00257b7c(gen_str_004a1eb4);
  }
  GT_LOAD_P(LocalView_p2_b06_01_NestedView_001bae8c_1, frame.slot_20[0])->u8_2ac = word;
  return FUN_002579ec(frame.slot_20);
}
