/* GT PSP EBOOT 0x0020e190 - leaf helper */
#include "p2r2_b08_00.h"
void gen_p2r2_b08_00_0020e190(u32 value, u32 value2, s32 value3, Arg3Object_fd4f70 *object4)
{
  Frame_0020e190 frame;
  s32 state;
  LocalView_p2r2_b08_00_0020e190_ptr *object_ptr;
  (void) value;
  (void) value2;
  if (0 < value3)
  {
    FUN_0020e150(frame.slot_20, value2);
    if (GT_LOAD_P(LocalView_p2r2_b08_00_NestedView_0020e190_1, frame.slot_20[0]) == 0)
    {
      FUN_00257b7c(gen_str_004a5930);
    }
    object_ptr = GT_LOAD_P(LocalView_p2r2_b08_00_0020e190_ptr, object4->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a5904);
    }
    state = GT_LOAD_FN(Vcall_0020e190_1, GT_LOAD_P(Vtable_0020e190_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
    GT_LOAD_P(LocalView_p2r2_b08_00_NestedView_0020e190_1, frame.slot_20[0])->u8_1d = state != 0;
    FUN_002579ec(frame.slot_20);
  }
  return;
}
