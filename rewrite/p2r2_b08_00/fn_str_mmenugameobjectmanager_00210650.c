/* GT PSP EBOOT 0x00210650 - leaf helper */
#include "p2r2_b08_00.h"
u32 fn_str_mmenugameobjectmanager_00210650(u32 value, u32 value2, s32 value3, Arg3Object_52cc19 *object4)
{
  Frame_00210650 frame;
  s32 state;
  LocalView_p2r2_b08_00_00210650_ptr *object_ptr;
  u8 result;
  (void) value;
  result = 1;
  if (0 < value3)
  {
    object_ptr = GT_LOAD_P(LocalView_p2r2_b08_00_00210650_ptr, object4->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a5a08);
    }
    state = GT_LOAD_FN(Vcall_00210650_1, GT_LOAD_P(Vtable_00210650_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
    result = state != 0;
  }
  FUN_00210610(frame.slot_20, value2);
  if (frame.slot_20[0] == 0)
  {
    FUN_00257b7c(gen_str_004a5a6c);
  }
  fn_str_mmanager_00210374(frame.slot_20[0], result);
  return FUN_4202_002579ec(frame.slot_20);
}
