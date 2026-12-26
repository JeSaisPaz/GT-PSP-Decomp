/* GT PSP EBOOT 0x001c3710 - leaf helper */
#include "b07_proj_r2_00.h"
u32 fn_str_mmanager_001c3710(Arg0Object_18a0ad *object)
{
  Frame_001c3710 frame;
  s32 state;
  FnPtr_001c3710_ptr word;
  s32 status;
  word = GT_LOAD_FN(FnPtr_001c3710_ptr, GT_LOAD_P(Vtable_001c3710_object, object->ptr_0)->ptr_108);
  FUN_00381eb8(frame.slot_1c, gen_str_004a23a0, frame.slot_1f);
  (*word)(object, frame.slot_1c);
  if (((GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_1c[0]) + (-4), 0xffffffff), state < 1)))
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
    FUN_fix7dea33_00257930(object->s32_38);
  }
  object->s32_38 = status;
  FUN_0038450c(object, gen_arru8_004f2f14, gt_u32_from_ptr((const void *)gen_func_001c6680));
  FUN_00383108(object, gen_str_004a24a8, gt_u32_from_ptr((const void *)gen_func_001c3ec0));
  FUN_00383108(object, gen_str_004a24b8, gt_u32_from_ptr((const void *)gen_func_001c40dc));
  FUN_00383108(object, gen_str_004a24cc, gt_u32_from_ptr((const void *)gen_func_001c40dc));
  FUN_00383108(object, gen_str_004a24e0, gt_u32_from_ptr((const void *)gen_func_001c00e4));
  FUN_00383108(object, gen_str_004a24f4, gt_u32_from_ptr((const void *)gen_func_001c6474));
  FUN_00383108(object, gen_str_004a2500, gt_u32_from_ptr((const void *)gen_func_001c6474));
  FUN_00383108(object, gen_str_004a2510, gt_u32_from_ptr((const void *)gen_func_001c6118));
  FUN_00383108(object, gen_str_004a251c, gt_u32_from_ptr((const void *)gen_func_001c1d80));
  FUN_00383108(object, gen_str_004a252c, gt_u32_from_ptr((const void *)gen_func_001c3314));
  FUN_003838e8(object, gen_str_004a253c, gt_u32_from_ptr((const void *)gen_func_001c2cb0), gt_u32_from_ptr((const void *)gen_func_001c2cb0));
  FUN_003838e8(object, gen_str_004a2548, gt_u32_from_ptr((const void *)gen_func_001c2da4), gt_u32_from_ptr((const void *)gen_func_001c2da4));
  FUN_003838e8(object, gen_str_004a2554, gt_u32_from_ptr((const void *)gen_func_001c2e98), gt_u32_from_ptr((const void *)gen_func_001c2e98));
  FUN_003838e8(object, gen_str_004a2560, gt_u32_from_ptr((const void *)gen_func_001c2f94), gt_u32_from_ptr((const void *)gen_func_001c2f94));
  FUN_00383108(object, gen_str_004a2570, gt_u32_from_ptr((const void *)gen_func_001c3090));
  FUN_00383108(object, gen_str_004a2584, gt_u32_from_ptr((const void *)gen_func_001c1cb8));
  FUN_00383108(object, gen_str_004a2594, gt_u32_from_ptr((const void *)gen_func_001c4ee0));
  FUN_00383108(object, gen_str_004a259c, gt_u32_from_ptr((const void *)gen_func_001c3418));
  FUN_00383108(object, gen_str_004a25ac, gt_u32_from_ptr((const void *)gen_func_001c3508));
  FUN_00383108(object, gen_str_004a25bc, gt_u32_from_ptr((const void *)gen_func_001c3610));
  FUN_00383108(object, gen_str_004a25cc, gt_u32_from_ptr((const void *)gen_func_001c5238));
  return FUN_00383108(object, gen_str_004a25d8, gt_u32_from_ptr((const void *)gen_func_001c00ec));
}
