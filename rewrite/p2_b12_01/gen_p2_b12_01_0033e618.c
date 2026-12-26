/* GT PSP EBOOT 0x0033e618 - leaf helper */
#include "p2_b12_01.h"
u32 gen_p2_b12_01_0033e618(Arg0Object_bc9956 *value, s32 value2, Arg2Object_984fae *value3, u8 value4)
{
  Frame_0033e618 frame;
  u64 result;
  result = GT_LOAD_FN(Vcall_0033e618_1, GT_LOAD_P(Vtable_0033e618_obj1, ((LocalView_p2_b12_01_0033e618_obj1 *) GT_LOAD_P(void, value->voidptr_b0))->ptr_0)->ptr_3c)(((LocalView_p2_b12_01_0033e618_obj1 *) GT_LOAD_P(void, value->voidptr_b0)), gt_ptr_from_u32(value2), value3, value4);
  value3->u64_8 = result;
  thunk_FUN_70d5_0033bf90(frame.slot_40, value2 + 0x12);
  FUN_0033ba3c(frame.slot_40, 0x4e9d);
  return GT_LOAD_FN(Vcall_0033e618_2, GT_LOAD_P(Vtable_0033e618_obj1, ((LocalView_p2_b12_01_0033e618_obj1 *) GT_LOAD_P(void, value->voidptr_b0))->ptr_0)->ptr_64)(GT_LOAD_P(void, value->voidptr_b0), value3, frame.slot_40, value4);
}
