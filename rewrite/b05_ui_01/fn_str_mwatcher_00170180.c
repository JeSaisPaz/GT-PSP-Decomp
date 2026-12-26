/* GT PSP EBOOT 0x00170180 - leaf helper */
#include "b05_ui_01.h"
u32 fn_str_mwatcher_00170180(Arg0Object_643e0a *object)
{
  Frame_00170180 frame;
  s32 state;
  FnPtr_00170180_ptr word;
  s32 status;
  word = GT_LOAD_FN(FnPtr_00170180_ptr, GT_LOAD_P(Vtable_00170180_object, object->ptr_0)->ptr_108);
  FUN_00381eb8(frame.slot_1c, gen_str_0049ebf0, frame.slot_1f);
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
  FUN_00383108(object, gen_str_0049ec40, gt_u32_from_ptr((const void *)gen_func_00170058));
  FUN_00383108(object, gen_str_0049ec48, gt_u32_from_ptr((const void *)gen_func_00170004));
  return FUN_003838e8(object, gen_str_0049ec50, gt_u32_from_ptr((const void *)gen_func_001700a4), gt_u32_from_ptr((const void *)gen_func_0016ff38));
}
