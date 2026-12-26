/* GT PSP EBOOT 0x0020e3e8 - leaf helper */
#include "p2r2_b08_00.h"
u32 fn_str_sync_mpeg_0020e3e8(Arg0Object_226238 *object)
{
  Frame_0020e3e8 frame;
  s32 state;
  FnPtr_0020e3e8_ptr word;
  s32 status;
  word = GT_LOAD_FN(FnPtr_0020e3e8_ptr, GT_LOAD_P(Vtable_0020e3e8_object, object->ptr_0)->ptr_108);
  FUN_00381eb8(frame.slot_1c, gen_str_004a5930, frame.slot_1f);
  (*word)(object, frame.slot_1c);
  if (((GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_1c[0]) + (-4), 0xffffffff), state < 1)))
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
  FUN_7570_003838e8(object, gen_str_004a597c, gt_u32_from_ptr((const void *)gen_func_0020e2e0), gt_u32_from_ptr((const void *)gen_func_0020e218));
  return FUN_7570_003838e8(object, gen_str_004a5988, gt_u32_from_ptr((const void *)gen_func_0020e364), gt_u32_from_ptr((const void *)gen_func_0020e190));
}
