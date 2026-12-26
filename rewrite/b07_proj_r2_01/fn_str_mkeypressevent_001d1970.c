/* GT PSP EBOOT 0x001d1970 - leaf helper */
#include "b07_proj_r2_01.h"
u32 fn_str_mkeypressevent_001d1970(Arg0Object_ee6949 *object)
{
  Frame_001d1970 frame;
  s32 state;
  FnPtr_001d1970_ptr word;
  s32 status;
  word = GT_LOAD_FN(FnPtr_001d1970_ptr, GT_LOAD_P(Vtable_001d1970_object, object->ptr_0)->ptr_108);
  FUN_00381eb8(frame.slot_1c, gen_str_004a2db0, frame.slot_1f);
  (*word)(object, frame.slot_1c);
  if (((GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc), &frame.slot_20);
  }
  status = FUN_001d1b30();
  if (status != 0)
  {
    FUN_00257a08(status);
  }
  if (object->s32_38 != 0)
  {
    FUN_00257930(GT_LOAD_P(void, object->voidptr_38));
  }
  object->s32_38 = status;
  FUN_b23f_0038450c(object, gen_arru8_004f2f14, gen_code_001d1a90);
  FUN_00386004(object, gen_arru8_004f2f24, gen_code_001d18d0);
  return FUN_7570_0038951c(object, gen_str_004a2dc0, gt_u32_from_ptr((const void *)gen_func_001d17ec), 0);
}
