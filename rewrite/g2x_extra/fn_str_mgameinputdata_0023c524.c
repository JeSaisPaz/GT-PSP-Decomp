/* GT PSP EBOOT 0x0023c524 - leaf helper */
#include "g2x_extra.h"
u32 fn_str_mgameinputdata_0023c524(Arg0Object_aad21f *object)
{
  Frame_0023c524 frame;
  s32 state;
  FnPtr_0023c524_ptr word;
  s32 status;
  word = (FnPtr_0023c524_ptr) ((__INTPTR_TYPE__) GT_LOAD_FN(FnPtr_0023c524_ptr, GT_LOAD_P(Vtable_0023c524_object, object->ptr_0)->ptr_108));
  FUN_b23f_00381eb8(frame.slot_1c, gen_str_004a9a84, frame.slot_1f);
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
  FUN_7570_0038951c(object, gen_str_004a9aa8, gt_u32_from_ptr((const void *) gen_func_0023bad8), 0);
  FUN_7570_0038951c(object, gen_str_004a9ab0, gt_u32_from_ptr((const void *) gen_func_0023bb80), 0);
  return FUN_7570_0038951c(object, gen_arru8_004a9af0, gt_u32_from_ptr((const void *) gen_func_0023c6e4), 0);
}
