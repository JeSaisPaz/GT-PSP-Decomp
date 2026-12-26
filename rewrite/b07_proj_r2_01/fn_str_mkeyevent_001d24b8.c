/* GT PSP EBOOT 0x001d24b8 - leaf helper */
#include "b07_proj_r2_01.h"
u32 fn_str_mkeyevent_001d24b8(Arg0Object_3bbbdf *object)
{
  Frame_001d24b8 frame;
  s32 state;
  FnPtr_001d24b8_ptr word;
  s32 status;
  word = GT_LOAD_FN(FnPtr_001d24b8_ptr, GT_LOAD_P(Vtable_001d24b8_object, object->ptr_0)->ptr_108);
  FUN_00381eb8(frame.slot_1c, gen_str_004a2e2c, frame.slot_1f);
  (*word)(object, frame.slot_1c);
  if (((GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc), &frame.slot_20);
  }
  status = FUN_00161418();
  if (status != 0)
  {
    FUN_00257a08(status);
  }
  if (object->s32_38 != 0)
  {
    FUN_00257930(GT_LOAD_P(void, object->voidptr_38));
  }
  object->s32_38 = status;
  FUN_c4f7_00386004(object, gen_arru8_004f2f24, gt_u32_from_ptr((const void *)gen_func_001d1e94));
  FUN_7570_0038951c(object, gen_str_004a2e38, gt_u32_from_ptr((const void *)gen_func_001d20f4), 0);
  FUN_003838e8(object, gen_str_004a2e44, gt_u32_from_ptr((const void *)gen_func_001d2190), gt_u32_from_ptr((const void *)gen_func_001d2190));
  FUN_003838e8(object, gen_str_004a2e4c, gt_u32_from_ptr((const void *)gen_func_001d2284), gt_u32_from_ptr((const void *)gen_func_001d2284));
  return FUN_7570_0038951c(object, gen_arru8_004a2e54, gt_u32_from_ptr((const void *)gen_func_001d2070), 0);
}
