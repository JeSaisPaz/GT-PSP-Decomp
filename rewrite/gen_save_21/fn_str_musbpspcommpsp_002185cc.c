/* GT PSP EBOOT 0x002185cc - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_musbpspcommpsp_002185cc(GenObj_save_21_arg0_49a900 *object)
{
  GenFrame_002185cc frame;
  s32 state;
  GenFp_002185cc_ptr word;
  void *handle;
  word = GT_LOAD_FN(GenFp_002185cc_ptr, GT_LOAD_P(GenVt_002185cc_object, object->f_0)->f_108);
  gen_callee_fedb89_00381eb8(frame.f_1c, gen_str_004a6224, frame.f_1f);
  (*word)(object, frame.f_1c);
  if (((GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc), &frame.f_20);
  }
  handle = gen_callee_1b2fd9_00272a94();
  if (handle != 0)
  {
    gen_callee_ff2808_00257a08(handle);
  }
  if (GT_LOAD_P(s32, object->f_38) != 0)
  {
    gen_callee_05bdeb_00257930(GT_LOAD_P(s32, object->f_38));
  }
  GT_STORE_P(object->f_38_ptr1 , handle);
  gen_callee_05808a_fixe8e207_0038450c(object, gen_arru8_004f2f14, gen_func_00218a40);
  gen_callee_4df4b3_00383108(object, gen_str_004a6278, gt_u32_from_ptr((const void *)gen_func_00218704));
  gen_callee_4df4b3_00383108(object, gen_str_004a628c, gt_u32_from_ptr((const void *)gen_func_002183b0));
  return gen_callee_753dff_0038951c(object, gen_str_004a62a0, gt_u32_from_ptr((const void *)gen_func_00218408), 0);
}
