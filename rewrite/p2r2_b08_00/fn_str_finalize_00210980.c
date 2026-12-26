/* GT PSP EBOOT 0x00210980 - leaf helper */
#include "p2r2_b08_00.h"
u32 fn_str_finalize_00210980(Arg0Object_c3176c *object)
{
  Frame_00210980 frame;
  s32 state;
  FnPtr_00210980_ptr word;
  s32 status;
  word = GT_LOAD_FN(FnPtr_00210980_ptr, GT_LOAD_P(Vtable_00210980_object, object->ptr_0)->ptr_108);
  FUN_00381eb8(frame.slot_1c, gen_str_004a5a6c, frame.slot_1f);
  (*word)(object, frame.slot_1c);
  if (((GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc), &frame.slot_20);
  }
  status = FUN_00226110();
  if (status != 0)
  {
    FUN_00257a08(status);
  }
  if (object->s32_38 != 0)
  {
    FUN_00257930(GT_LOAD_P(void, object->voidptr_38));
  }
  object->s32_38 = status;
  FUN_0038450c(object, gen_arru8_004f2f14, gt_u32_from_ptr((const void *)gen_func_00210940));
  FUN_00383108(object, gen_str_004a5aac, gt_u32_from_ptr((const void *)gen_func_00210ff0));
  FUN_00383108(object, gen_str_004a5ab8, gt_u32_from_ptr((const void *)gen_func_002106ec));
  FUN_00383108(object, gen_str_004a5ac4, gt_u32_from_ptr((const void *)gen_func_00210650));
  FUN_00383108(object, gen_str_004a5ad0, gt_u32_from_ptr((const void *)gen_func_0021103c));
  FUN_00383108(object, gen_str_004a5ae0, gt_u32_from_ptr((const void *)gen_func_0021111c));
  FUN_00383108(object, gen_arru8_004a5ae8, gt_u32_from_ptr((const void *)gen_func_0021024c));
  return FUN_00383108(object, gen_str_004a5af0, gt_u32_from_ptr((const void *)gen_func_00210254));
}
