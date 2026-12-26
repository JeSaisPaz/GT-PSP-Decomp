/* GT PSP EBOOT 0x00209dc0 - leaf helper */
#include "p2_b08_00.h"
u32 fn_str_inner_pad_top_00209dc0(Arg0Object_77c694 *object)
{
  Frame_00209dc0 frame;
  s32 state;
  FnPtr_00209dc0_ptr word;
  s32 status;
  word = GT_LOAD_FN(FnPtr_00209dc0_ptr, GT_LOAD_P(Vtable_00209dc0_object, object->ptr_0)->ptr_108);
  FUN_00381eb8(frame.slot_1c, gen_arru8_004a5574, frame.slot_1f);
  (*word)(object, frame.slot_1c);
  if (((GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc), &frame.slot_20);
  }
  status = FUN_001fc3b4();
  if (status != 0)
  {
    FUN_00257a08(status);
  }
  if (object->s32_38 != 0)
  {
    FUN_00257930(GT_LOAD_P(void, object->voidptr_38));
  }
  object->s32_38 = status;
  FUN_0038450c(object, gen_arru8_004f2f14, gt_u32_from_ptr((const void *)gen_func_00209a0c));
  FUN_7570_003838e8(object, gen_str_004a5494, gt_u32_from_ptr((const void *)gen_func_00209a4c), gt_u32_from_ptr((const void *)gen_func_00209a4c));
  FUN_7570_003838e8(object, gen_str_004a54a4, gt_u32_from_ptr((const void *)gen_func_00209b48), gt_u32_from_ptr((const void *)gen_func_00209b48));
  FUN_7570_003838e8(object, gen_str_004a54b4, gt_u32_from_ptr((const void *)gen_func_00209c44), gt_u32_from_ptr((const void *)gen_func_00209c44));
  return FUN_003838e8(object, gen_str_004a54c4, gen_code_00209870, gen_code_00209870);
}
