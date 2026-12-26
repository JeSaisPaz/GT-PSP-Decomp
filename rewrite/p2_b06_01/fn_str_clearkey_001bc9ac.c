/* GT PSP EBOOT 0x001bc9ac - leaf helper */
#include "p2_b06_01.h"
u32 fn_str_clearkey_001bc9ac(Arg0Object_d99e0b *object)
{
  Frame_001bc9ac frame;
  s32 state;
  FnPtr_001bc9ac_ptr word;
  s32 status;
  word = GT_LOAD_FN(FnPtr_001bc9ac_ptr, GT_LOAD_P(Vtable_001bc9ac_object, object->ptr_0)->ptr_108);
  FUN_00381eb8(frame.slot_1c, gen_str_004a1eb4, frame.slot_1f);
  (*word)(object, frame.slot_1c);
  if (((GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc), &frame.slot_20);
  }
  status = FUN_001db9e4();
  if (status != 0)
  {
    FUN_00257a08(status);
  }
  if (object->s32_38 != 0)
  {
    FUN_fix7dea33_00257930(object->s32_38);
  }
  object->s32_38 = status;
  FUN_0038450c(object, gen_arru8_004f2f14, gt_u32_from_ptr((const void *)gen_func_001bbeb0));
  FUN_00382fb0(object, gen_str_004a1f24, gt_u32_from_ptr((const void *)gen_func_001ba834));
  FUN_00382fb0(object, gen_str_004a1f30, gt_u32_from_ptr((const void *)gen_func_001ba83c));
  FUN_00382fb0(object, gen_str_004a1f3c, gt_u32_from_ptr((const void *)gen_func_001ba844));
  FUN_00382fb0(object, gen_str_004a1f44, gt_u32_from_ptr((const void *)gen_func_001ba84c));
  FUN_00382fb0(object, gen_str_004a1f50, gt_u32_from_ptr((const void *)gen_func_001ba854));
  FUN_00382fb0(object, gen_str_004a1f5c, gt_u32_from_ptr((const void *)gen_func_001ba85c));
  FUN_00382fb0(object, gen_str_004a1f68, gt_u32_from_ptr((const void *)gen_func_001ba864));
  FUN_7570_003838e8(object, gen_str_004a1f74, gt_u32_from_ptr((const void *)gen_func_001bcea8), gt_u32_from_ptr((const void *)gen_func_001bd368));
  FUN_00383108(object, gen_str_004a1f80, gt_u32_from_ptr((const void *)gen_func_001bd21c));
  FUN_00383108(object, gen_str_004a1f8c, gt_u32_from_ptr((const void *)gen_func_001bcda8));
  FUN_00383108(object, gen_str_004a1f9c, gt_u32_from_ptr((const void *)gen_func_001bae8c));
  FUN_00383108(object, gen_str_004a1fa8, gt_u32_from_ptr((const void *)gen_func_001bbca8));
  FUN_00383108(object, gen_arru8_004a1fb4, gt_u32_from_ptr((const void *)gen_func_001bd51c));
  FUN_00383108(object, gen_str_004a1fbc, gt_u32_from_ptr((const void *)gen_func_001bd1d0));
  FUN_00383108(object, gen_str_004a1fc4, gt_u32_from_ptr((const void *)gen_func_001bbef0));
  FUN_00383108(object, gen_str_004a1fd0, gt_u32_from_ptr((const void *)gen_func_001bbf7c));
  FUN_00383108(object, gen_str_004a1fdc, gt_u32_from_ptr((const void *)gen_func_001bc008));
  FUN_00383108(object, gen_str_004a1fec, gt_u32_from_ptr((const void *)gen_func_001bc094));
  FUN_00383108(object, gen_str_004a1ff8, gt_u32_from_ptr((const void *)gen_func_001bb400));
  FUN_00383108(object, gen_str_004a2000, gt_u32_from_ptr((const void *)gen_func_001bc160));
  FUN_00383108(object, gen_str_004a2008, gt_u32_from_ptr((const void *)gen_func_001bc1e8));
  FUN_7570_003838e8(object, gen_arru8_004a2010, gt_u32_from_ptr((const void *)gen_func_001bc270), gt_u32_from_ptr((const void *)gen_func_001bc270));
  FUN_7570_003838e8(object, gen_str_004a2014, gt_u32_from_ptr((const void *)gen_func_001bc360), gt_u32_from_ptr((const void *)gen_func_001bc360));
  FUN_7570_003838e8(object, gen_str_004a2020, gt_u32_from_ptr((const void *)gen_func_001bc450), gt_u32_from_ptr((const void *)gen_func_001bc450));
  FUN_00383108(object, gen_str_004a202c, gt_u32_from_ptr((const void *)gen_func_001bb634));
  FUN_00383108(object, gen_str_004a203c, gt_u32_from_ptr((const void *)gen_func_001bb978));
  FUN_00383108(object, gen_str_004a204c, gt_u32_from_ptr((const void *)gen_func_001bb86c));
  FUN_00383108(object, gen_str_004a2054, gt_u32_from_ptr((const void *)gen_func_001bb92c));
  FUN_00383108(object, gen_str_004a2060, gt_u32_from_ptr((const void *)gen_func_001bba78));
  FUN_00383108(object, gen_str_004a2070, gt_u32_from_ptr((const void *)gen_func_001bb78c));
  FUN_00383108(object, gen_str_004a2080, gt_u32_from_ptr((const void *)gen_func_001bc538));
  return FUN_003838e8(object, gen_str_004a208c, gen_code_003fbcb0, gen_code_003fbbcc);
}
