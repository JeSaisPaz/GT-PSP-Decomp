/* GT PSP EBOOT 0x00267044 - leaf helper */
#include "g2x_extra.h"
u32 fn_str_stringstream_00267044(Arg0Object_2dcfef *object)
{
  Frame_00267044 frame;
  s32 state;
  FnPtr_00267044_ptr word;
  s32 status;
  word = (FnPtr_00267044_ptr) ((__INTPTR_TYPE__) GT_LOAD_FN(FnPtr_00267044_ptr, GT_LOAD_P(Vtable_00267044_object, object->ptr_0)->ptr_108));
  FUN_b23f_00381eb8(frame.slot_1c, gen_str_004ac56c, frame.slot_1f);
  (*word)(object, frame.slot_1c);
  if (((GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc), &frame.slot_20);
  }
  status = FUN_0026d9ac();
  if (status != 0)
  {
    FUN_00257a08(status);
  }
  if (object->s32_38 != 0)
  {
    FUN_00257930(GT_LOAD_P(void, object->voidptr_38));
  }
  object->s32_38 = status;
  FUN_0038450c(object, gen_arru8_004f2f14, gt_u32_from_ptr((const void *) gen_func_00267640));
  FUN_00386004(object, gen_arru8_004f2f24, gt_u32_from_ptr((const void *) gen_func_002672bc));
  return FUN_b23f_00383108(object, gen_arru8_004ac57c, gen_code_00267160);
}
