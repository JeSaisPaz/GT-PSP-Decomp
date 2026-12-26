/* GT PSP EBOOT 0x00217cc4 - leaf helper */
#include "p2r2_b08_00.h"
u32 fn_str_mvoucher_00217cc4(Arg0Object_843416 *object)
{
  Frame_00217cc4 frame;
  s32 state;
  FnPtr_00217cc4_ptr word;
  s32 status;
  word = GT_LOAD_FN(FnPtr_00217cc4_ptr, GT_LOAD_P(Vtable_00217cc4_object, object->ptr_0)->ptr_108);
  FUN_00381eb8(frame.slot_1c, gen_str_004a6104, frame.slot_1f);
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
  FUN_0038450c(object, gen_arru8_004f2f14, gt_u32_from_ptr((const void *)gen_func_00218020));
  FUN_00383108(object, gen_str_004a6134, gt_u32_from_ptr((const void *)gen_func_00217720));
  FUN_00383108(object, gen_str_004a6144, gt_u32_from_ptr((const void *)gen_func_002177b4));
  FUN_00383108(object, gen_str_004a6154, gt_u32_from_ptr((const void *)gen_func_00217848));
  FUN_00383108(object, gen_str_004a6160, gt_u32_from_ptr((const void *)gen_func_002178dc));
  FUN_00383108(object, gen_str_004a616c, gt_u32_from_ptr((const void *)gen_func_00217970));
  FUN_00383108(object, gen_str_004a6178, gt_u32_from_ptr((const void *)gen_func_00217a04));
  FUN_00383108(object, gen_str_004a6184, gt_u32_from_ptr((const void *)gen_func_00217a98));
  return FUN_00383108(object, gen_str_004a6194, gt_u32_from_ptr((const void *)gen_func_00217c30));
}
