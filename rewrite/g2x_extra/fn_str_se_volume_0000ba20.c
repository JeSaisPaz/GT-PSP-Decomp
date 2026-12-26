/* GT PSP EBOOT 0x0000ba20 - leaf helper */
#include "g2x_extra.h"
u32 fn_str_se_volume_0000ba20(Arg0Object_26fd84 *object)
{
  Frame_0000ba20 frame;
  s32 state;
  FnPtr_0000ba20_ptr word;
  s32 status;
  word = (FnPtr_0000ba20_ptr) ((__INTPTR_TYPE__) GT_LOAD_FN(FnPtr_0000ba20_ptr, GT_LOAD_P(Vtable_0000ba20_object, object->ptr_0)->ptr_108));
  FUN_b23f_00381eb8(frame.slot_1c, gen_str_004946f4, frame.slot_1f);
  (*word)(object, frame.slot_1c);
  if (((GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc), &frame.slot_20);
  }
  status = FUN_00161b18();
  if (status != 0)
  {
    FUN_00257a08(status);
  }
  if (object->s32_38 != 0)
  {
    FUN_00257930(GT_LOAD_P(void, object->voidptr_38));
  }
  object->s32_38 = status;
  FUN_0038450c(object, gen_arru8_004f2f14, gt_u32_from_ptr((const void *) gen_func_0000be54));
  FUN_00383108(object, gen_str_004947bc, gt_u32_from_ptr((const void *) gen_func_0000b100));
  FUN_00383108(object, gen_str_004947c4, gt_u32_from_ptr((const void *) gen_func_000112f8));
  FUN_00383108(object, gen_arru8_004947cc, gt_u32_from_ptr((const void *) gen_func_0000b1a8));
  FUN_b23f_00383108(object, gen_str_004947d0, gen_code_0000bc00);
  FUN_00383108(object, gen_str_004947dc, gt_u32_from_ptr((const void *) gen_func_0000dd30));
  FUN_00383108(object, gen_str_004947e8, gt_u32_from_ptr((const void *) gen_func_0000b1f4));
  FUN_00383108(object, gen_str_004947fc, gt_u32_from_ptr((const void *) gen_func_0000b27c));
  FUN_00383108(object, gen_str_00494804, gt_u32_from_ptr((const void *) gen_func_0000b2c8));
  FUN_00383108(object, gen_str_00494818, gt_u32_from_ptr((const void *) gen_func_0000b364));
  return FUN_003838e8(object, gen_str_00494828, gt_u32_from_ptr((const void *) gen_func_0000b470), gt_u32_from_ptr((const void *) gen_func_0000b470));
}
