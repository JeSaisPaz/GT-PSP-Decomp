/* GT PSP EBOOT 0x001ad39c - leaf helper */
#include "p2_b06_00.h"
void gen_p2_b06_00_001ad39c(Arg0Object_757e18 *value)
{
  Frame_001ad39c frame;
  LocalView_p2_b06_00_001ad39c_ptr *object_ptr;
  object_ptr = GT_LOAD_P(LocalView_p2_b06_00_001ad39c_ptr, value->ptr_bc);
  if (object_ptr != 0)
  {
    GT_LOAD_FN(Vcall_001ad39c_1, GT_LOAD_P(Vtable_001ad39c_ptr, object_ptr->ptr_0)->ptr_164)(object_ptr, value);
  }
  frame.slot_24 = value->s32_18;
  frame.slot_20 = value->u32_1c;
  frame.slot_1c = value->s32_20;
  value->u32_18 = 0;
  value->u32_1c = 0;
  value->u32_20 = 0;
  FUN_003f4b48(frame.slot_24, frame.slot_20, frame.slot_3e);
  if (frame.slot_24 != 0)
  {
    thunk_FUN_00331254(frame.slot_24, ((frame.slot_1c - frame.slot_24) >> 2) << 2, 4);
  }
  frame.slot_30 = value->s32_24;
  frame.slot_2c = value->u32_28;
  frame.slot_28 = value->s32_2c;
  value->u32_24 = 0;
  value->u32_28 = 0;
  value->u32_2c = 0;
  FUN_003f4b48(frame.slot_30, frame.slot_2c, &frame.slot_3f);
  if (frame.slot_30 != 0)
  {
    thunk_FUN_00331254(frame.slot_30, ((frame.slot_28 - frame.slot_30) >> 2) << 2, 4);
  }
  frame.slot_3c = value->s32_30;
  frame.slot_38 = value->u32_34;
  frame.slot_34 = value->s32_38;
  value->u32_30 = 0;
  value->u32_38 = 0;
  value->u32_34 = 0;
  FUN_003f4b48(frame.slot_3c, frame.slot_38, &frame.slot_40);
  if (frame.slot_3c != 0)
  {
    thunk_FUN_00331254(frame.slot_3c, ((frame.slot_34 - frame.slot_3c) >> 2) << 2, 4);
  }
  return;
}
