/* GT PSP EBOOT 0x001f9e5c - leaf helper */
#include "b07_proj_03.h"
u32 fn_str_priority_001f9e5c(Arg0Object_55110d *object)
{
  Frame_001f9e5c frame;
  s32 state;
  FnPtr_001f9e5c_ptr word;
  s32 status;
  word = GT_LOAD_FN(FnPtr_001f9e5c_ptr, GT_LOAD_P(Vtable_001f9e5c_object, object->ptr_0)->ptr_108);
  FUN_00381eb8(frame.slot_1c, gen_str_004a4818, frame.slot_1f);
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
  FUN_7570_0038951c(object, gen_str_004a4820, gt_u32_from_ptr((const void *)gen_func_001f9c8c), 0);
  FUN_003838e8(object, gen_str_004a4828, gt_u32_from_ptr((const void *)gen_func_001f9d0c), gt_u32_from_ptr((const void *)gen_func_001f9d0c));
  return FUN_00383108(object, gen_str_004a4834, gt_u32_from_ptr((const void *)gen_func_001f9bbc));
}
