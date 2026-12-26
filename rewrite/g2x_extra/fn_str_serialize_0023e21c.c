/* GT PSP EBOOT 0x0023e21c - leaf helper */
#include "g2x_extra.h"
u32 fn_str_serialize_0023e21c(Arg0Object_2e3bad *object)
{
  Frame_0023e21c frame;
  s32 state;
  FnPtr_0023e21c_ptr word;
  s32 status;
  word = (FnPtr_0023e21c_ptr) ((__INTPTR_TYPE__) GT_LOAD_FN(FnPtr_0023e21c_ptr, GT_LOAD_P(Vtable_0023e21c_object, object->ptr_0)->ptr_108));
  FUN_b23f_00381eb8(frame.slot_2c, gen_str_004a9bcc, frame.slot_2f);
  (*word)(object, frame.slot_2c);
  if (((GT_LOAD_P(u8, frame.slot_2c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_2c[0]) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_2c[0]) + (-0xc), &frame.slot_30);
  }
  FUN_0038450c(object, gen_arru8_004f2f14, gt_u32_from_ptr((const void *) gen_func_0023d48c));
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
  FUN_00383108(object, gen_arru8_004a9cf8, gt_u32_from_ptr((const void *) gen_func_0023d414));
  FUN_00383108(object, gen_arru8_004a9ccc, gt_u32_from_ptr((const void *) gen_func_0023e4a0));
  FUN_00383108(object, gen_str_004a9cd4, gt_u32_from_ptr((const void *) gen_func_0023e4a0));
  return FUN_7570_0038951c(object, gen_arru8_004a9d00, gt_u32_from_ptr((const void *) gen_func_0023d4cc), 0);
}
