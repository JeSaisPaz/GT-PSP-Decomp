/* GT PSP EBOOT 0x0021ee38 - leaf helper */
#include "g2x_extra.h"
u32 fn_str_msoundcontext_0021ee38(Arg0Object_2ccd1b *object)
{
  Frame_0021ee38 frame;
  s32 state;
  FnPtr_0021ee38_ptr word;
  s32 status;
  word = (FnPtr_0021ee38_ptr) ((__INTPTR_TYPE__) GT_LOAD_FN(FnPtr_0021ee38_ptr, GT_LOAD_P(Vtable_0021ee38_object, object->ptr_0)->ptr_108));
  FUN_b23f_00381eb8(frame.slot_1c, gen_str_004a6a84, frame.slot_1f);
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
    FUN_00257930(GT_LOAD_P(void, object->voidptr_38));
  }
  object->s32_38 = status;
  FUN_0038450c(object, gen_arru8_004f2f14, gt_u32_from_ptr((const void *) gen_func_0021e40c));
  FUN_003838e8(object, gen_str_004a6adc, gt_u32_from_ptr((const void *) gen_func_0021e4c8), gt_u32_from_ptr((const void *) gen_func_0021e4c8));
  FUN_003838e8(object, gen_str_004a6af0, gt_u32_from_ptr((const void *) gen_func_0021e5b0), gt_u32_from_ptr((const void *) gen_func_0021e5b0));
  FUN_003838e8(object, gen_str_004a6b08, gt_u32_from_ptr((const void *) gen_func_0021e698), gt_u32_from_ptr((const void *) gen_func_0021e698));
  FUN_003838e8(object, gen_str_004a6b1c, gt_u32_from_ptr((const void *) gen_func_0021e210), gt_u32_from_ptr((const void *) gen_func_0021e210));
  FUN_003838e8(object, gen_str_004a6b30, gt_u32_from_ptr((const void *) gen_func_0021e780), gt_u32_from_ptr((const void *) gen_func_0021e780));
  FUN_003838e8(object, gen_str_004a6b4c, gt_u32_from_ptr((const void *) gen_func_0021e868), gt_u32_from_ptr((const void *) gen_func_0021e868));
  FUN_003838e8(object, gen_str_004a6b5c, gt_u32_from_ptr((const void *) gen_func_0021e950), gt_u32_from_ptr((const void *) gen_func_0021e950));
  FUN_003838e8(object, gen_str_004a6b6c, gt_u32_from_ptr((const void *) gen_func_0021ea38), gt_u32_from_ptr((const void *) gen_func_0021ea38));
  FUN_003838e8(object, gen_str_004a6b80, gt_u32_from_ptr((const void *) gen_func_0021eb20), gt_u32_from_ptr((const void *) gen_func_0021eb20));
  FUN_003838e8(object, gen_str_004a6b94, gt_u32_from_ptr((const void *) gen_func_0021ec08), gt_u32_from_ptr((const void *) gen_func_0021ec08));
  FUN_00383108(object, gen_str_004a6ba4, gt_u32_from_ptr((const void *) gen_func_0021e090));
  FUN_003838e8(object, gen_str_004a6bb8, gt_u32_from_ptr((const void *) gen_func_0021f5f8), gt_u32_from_ptr((const void *) gen_func_0021f5f8));
  FUN_02f4_003838e8(object, gen_str_004a6bc8, gen_code_0021ee28, gen_code_0021ee28);
  FUN_02f4_003838e8(object, gen_str_004a6bdc, gen_code_0021ee18, gen_code_0021ee18);
  FUN_02f4_003838e8(object, gen_str_004a6bf0, gen_code_0021ee08, gen_code_0021ee08);
  FUN_00383108(object, gen_str_004a6c04, gt_u32_from_ptr((const void *) gen_func_0021f3b0));
  FUN_b23f_00383108(object, gen_str_004a6c1c, gen_code_0021f118);
  FUN_b23f_00383108(object, gen_str_004a6c34, gen_code_0021ded4);
  return FUN_b23f_00383108(object, gen_str_004a6c3c, gen_code_0021dedc);
}
