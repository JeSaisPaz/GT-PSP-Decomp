/* GT PSP EBOOT 0x00032544 - leaf helper */
#include "g3_missing.h"
u32 fn_str_mracesound_00032544(Arg0Object_af8331 *object)
{
  Frame_00032544 frame;
  s32 state;
  FnPtr_00032544_ptr word;
  s32 status;
  word = (FnPtr_00032544_ptr) ((__INTPTR_TYPE__) GT_LOAD_FN(FnPtr_00032544_ptr, GT_LOAD_P(Vtable_00032544_object, object->ptr_0)->ptr_108));
  FUN_00381eb8(frame.slot_1c, gen_str_004977b8, frame.slot_1f);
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
  FUN_0038450c(object, gen_arru8_004f2f14, gt_u32_from_ptr((const void *) gen_func_00031ddc));
  FUN_00382fb0(object, gen_str_00497810, gt_u32_from_ptr((const void *) gen_func_000319e0));
  FUN_00382fb0(object, gen_str_0049782c, gt_u32_from_ptr((const void *) gen_func_0003328c));
  FUN_00382fb0(object, gen_str_00497840, gt_u32_from_ptr((const void *) gen_func_0003312c));
  FUN_003838e8(object, gen_str_00497854, gt_u32_from_ptr((const void *) gen_func_00031c58), gt_u32_from_ptr((const void *) gen_func_00031c58));
  FUN_003838e8(object, gen_str_0049785c, gt_u32_from_ptr((const void *) gen_func_00031e1c), gt_u32_from_ptr((const void *) gen_func_00031e1c));
  FUN_003838e8(object, gen_str_0049786c, gt_u32_from_ptr((const void *) gen_func_00031f04), gt_u32_from_ptr((const void *) gen_func_00031f04));
  FUN_003838e8(object, gen_str_0049787c, gt_u32_from_ptr((const void *) gen_func_00031f8c), gt_u32_from_ptr((const void *) gen_func_00031f8c));
  FUN_003838e8(object, gen_str_0049788c, gt_u32_from_ptr((const void *) gen_func_00032014), gt_u32_from_ptr((const void *) gen_func_00032014));
  FUN_003838e8(object, gen_str_004978a4, gt_u32_from_ptr((const void *) gen_func_0003209c), gt_u32_from_ptr((const void *) gen_func_0003209c));
  FUN_003838e8(object, gen_str_004978bc, gt_u32_from_ptr((const void *) gen_func_000322a0), gt_u32_from_ptr((const void *) gen_func_000322a0));
  FUN_003838e8(object, gen_str_004978cc, gt_u32_from_ptr((const void *) gen_func_00032538), gt_u32_from_ptr((const void *) gen_func_00032538));
  FUN_003838e8(object, gen_str_004978dc, gt_u32_from_ptr((const void *) gen_func_00032294), gt_u32_from_ptr((const void *) gen_func_00032294));
  FUN_003838e8(object, gen_str_004978ec, gt_u32_from_ptr((const void *) gen_func_0003252c), gt_u32_from_ptr((const void *) gen_func_0003252c));
  FUN_003838e8(object, gen_str_004978fc, gt_u32_from_ptr((const void *) gen_func_00033120), gt_u32_from_ptr((const void *) gen_func_00033120));
  FUN_003838e8(object, gen_str_0049790c, gt_u32_from_ptr((const void *) gen_func_00032288), gt_u32_from_ptr((const void *) gen_func_00032288));
  FUN_003838e8(object, gen_str_00497920, gt_u32_from_ptr((const void *) gen_func_00032520), gt_u32_from_ptr((const void *) gen_func_00032520));
  FUN_003838e8(object, gen_str_00497934, gt_u32_from_ptr((const void *) gen_func_0003227c), gt_u32_from_ptr((const void *) gen_func_0003227c));
  FUN_003838e8(object, gen_str_00497948, gt_u32_from_ptr((const void *) gen_func_00032514), gt_u32_from_ptr((const void *) gen_func_00032514));
  FUN_003838e8(object, gen_str_0049795c, gt_u32_from_ptr((const void *) gen_func_00033114), gt_u32_from_ptr((const void *) gen_func_00033114));
  return FUN_00382fb0(object, gen_str_00497970, gt_u32_from_ptr((const void *) gen_func_00032844));
}
