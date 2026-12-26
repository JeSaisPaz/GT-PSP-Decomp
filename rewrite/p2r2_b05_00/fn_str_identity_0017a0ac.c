/* GT PSP EBOOT 0x0017a0ac - leaf helper */
#include "p2r2_b05_00.h"
u32 fn_str_identity_0017a0ac(Arg0Object_2131bc *object)
{
  Frame_0017a0ac frame;
  s32 state;
  FnPtr_0017a0ac_ptr word;
  s32 status;
  word = GT_LOAD_FN(FnPtr_0017a0ac_ptr, GT_LOAD_P(Vtable_0017a0ac_object, object->ptr_0)->ptr_108);
  FUN_00381eb8(frame.slot_1c, gen_str_0049f34c, frame.slot_1f);
  (*word)(object, frame.slot_1c);
  if (((GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc), &frame.slot_20);
  }
  status = FUN_00272a94();
  if (status != 0)
  {
    FUN_00257a08(status);
  }
  if (object->s32_38 != 0)
  {
    FUN_00257930(GT_LOAD_P(void, object->voidptr_38));
  }
  object->s32_38 = status;
  FUN_0038450c(object, gen_arru8_004f2f14, gt_u32_from_ptr((const void *)gen_func_0017a00c));
  FUN_00383108(object, gen_str_0049f358, gt_u32_from_ptr((const void *)gen_func_00179c1c));
  FUN_00383108(object, gen_str_0049f360, gt_u32_from_ptr((const void *)gen_func_00179cec));
  FUN_00383108(object, gen_str_0049f36c, gt_u32_from_ptr((const void *)gen_func_00179dbc));
  FUN_00383108(object, gen_str_0049f374, gt_u32_from_ptr((const void *)gen_func_00179e4c));
  FUN_00383108(object, gen_str_0049f37c, gt_u32_from_ptr((const void *)gen_func_00179edc));
  return FUN_00383108(object, gen_str_0049f384, gt_u32_from_ptr((const void *)gen_func_00179b90));
}
