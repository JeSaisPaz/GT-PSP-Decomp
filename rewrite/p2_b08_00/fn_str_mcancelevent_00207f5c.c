/* GT PSP EBOOT 0x00207f5c - leaf helper */
#include "p2_b08_00.h"
u32 fn_str_mcancelevent_00207f5c(Arg0Object_637f11 *object)
{
  Frame_00207f5c frame;
  s32 state;
  FnPtr_00207f5c_ptr word;
  s32 status;
  word = GT_LOAD_FN(FnPtr_00207f5c_ptr, GT_LOAD_P(Vtable_00207f5c_object, object->ptr_0)->ptr_108);
  FUN_00381eb8(frame.slot_1c, gen_str_004a52dc, frame.slot_1f);
  (*word)(object, frame.slot_1c);
  if (((GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc), &frame.slot_20);
  }
  status = FUN_00161418();
  if (status != 0)
  {
    FUN_00257a08(status);
  }
  if (object->s32_38 != 0)
  {
    FUN_00257930(GT_LOAD_P(void, object->voidptr_38));
  }
  object->s32_38 = status;
  FUN_0038450c(object, gen_arru8_004f2f14, gt_u32_from_ptr((const void *)gen_func_00207eb8));
  return FUN_c4f7_00386004(object, gen_arru8_004f2f24, gt_u32_from_ptr((const void *)gen_func_00207c44));
}
